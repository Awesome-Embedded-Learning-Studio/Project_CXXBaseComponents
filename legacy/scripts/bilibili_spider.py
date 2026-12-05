#!/usr/bin/env python3
"""
B站视频合集爬虫 — 安全重写版

旧版问题:
  1. API 调用不带 cookie → 被 B 站风控挡(返回 HTML 而非 JSON)
  2. 末尾 open("video_list.md","w") 直接覆盖 → 会冲掉手工分组版
  3. PROJECT_MAPPING 缺 miniwget / dirscanner / filecopier → 抓到也归类错
  4. 无分页 → 合集 >30 条会漏

本版改动:
  - 职责单一:只抓数据,输出到 scripts/bilibili_data.json,绝不覆盖任何 md
  - cookie 支持:--cookie 参数 / BILIBILI_COOKIE 环境变量 / ~/.config/bilibili/cookie.txt
  - 正确的 Referer + Origin + 自动分页(取完整个合集)
  - 风控/异常明确报错,不静默 crash
  - 补全项目关键词(含 miniwget),输出 suggested_category 供人工归类参考

用法:
  # 带 cookie(推荐,登录态从浏览器复制):
  BILIBILI_COOKIE="SESSDATA=xxx; buvid3=yyy" python3 scripts/bilibili_spider.py
  # 或:
  python3 scripts/bilibili_spider.py --cookie "SESSDATA=xxx; buvid3=yyy"
  # 自定义合集:
  python3 scripts/bilibili_spider.py --season-id 7045956

获取 cookie:浏览器登录 B 站 → F12 → Network → 任一 api.bilibili.com 请求 → 复制 Cookie 头整行。
"""

import argparse
import json
import os
import sys
import urllib.request
import urllib.error
from collections import Counter
from pathlib import Path

# ============================================================
# 配置(默认值,可用 CLI 覆盖)
# ============================================================
DEFAULT_MID = 294645890
DEFAULT_SEASON_ID = 7045956
UA = ("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 "
      "(KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36")

# 抓到后给个「建议分类」提示;最终如何归入 video_list.md 仍由人/AI 决定
# 顺序敏感:mimalloc 必须在 anatomy_memory 之前(标题"mimalloc"含子串"malloc",
# 若 anatomy_memory 用 "malloc" 作关键词会把 mimalloc 抢走)
PROJECT_KEYWORDS = [
    (["argparser", "命令行", "参数解析", "arg是啥"], "ArgParser"),
    (["mimalloc"], "mimalloc"),
    (["内存池", "mempool", "freelist", "centralpool", "threadcache", "malloc咋不行", "内存池本尊", "适配标准库"], "anatomy_memory"),
    (["iniparser", " ini", "split", "trim", "string_view", "optional", "需求细化", "手写ini", "cmake速讲"], "IniParser"),
    (["文件拷贝", "进度条", "拷贝器"], "FileCopier"),
    (["dirscan", "目录扫描", "filesystem", "topk", "top-k", "递归目录", "fs::path"], "DirScanner"),
    (["miniwget", "wget", "parse_url", "url解析", "url请求", "包管理", "下载器"], "miniwget"),
]


def suggest_category(title):
    t = (title or "").lower()
    for kws, name in PROJECT_KEYWORDS:
        if any(k in t for k in kws):
            return name
    return "未归类"


# ============================================================
# cookie 读取(参数 > 环境变量 > 文件)
# ============================================================
def load_cookie(cli_cookie):
    if cli_cookie:
        return cli_cookie.strip()
    env = os.environ.get("BILIBILI_COOKIE", "").strip()
    if env:
        return env
    p = Path.home() / ".config" / "bilibili" / "cookie.txt"
    if p.exists():
        return p.read_text(encoding="utf-8").strip()
    return ""


# ============================================================
# 抓取:分页 + 多 endpoint fallback
# ============================================================
def fetch_archives(mid, season_id, cookie, page_size=30):
    headers = {
        "User-Agent": UA,
        "Referer": f"https://space.bilibili.com/{mid}/lists/{season_id}",
        "Origin": "https://space.bilibili.com",
        "Accept": "application/json, text/plain, */*",
    }
    if cookie:
        headers["Cookie"] = cookie

    # 两条 endpoint:新的 seasons API(分页)、旧的 series API(单页 ps)
    endpoints = [
        ("seasons", lambda p: (
            "https://api.bilibili.com/x/polymer/web-space/seasons_archives_list"
            f"?mid={mid}&season_id={season_id}&sort_reverse=false"
            f"&page_num={p}&page_size={page_size}")),
        ("series", lambda p: (
            "https://api.bilibili.com/x/series/series_archives_list"
            f"?mid={mid}&series_id={season_id}&ps=100")),
    ]

    last_err = None
    for name, make_url in endpoints:
        page = 1
        got = []
        try:
            while True:
                url = make_url(page)
                req = urllib.request.Request(url, headers=headers)
                with urllib.request.urlopen(req, timeout=15) as resp:
                    raw = resp.read().decode("utf-8", errors="replace")
                # 风控页检测:B 站风控会返回 HTML 而非 JSON
                if not raw.lstrip().startswith("{"):
                    last_err = f"[{name}] 返回非 JSON(疑似风控页,多半缺 cookie)"
                    break
                data = json.loads(raw)
                if data.get("code") != 0:
                    last_err = f"[{name}] API code={data.get('code')} msg={data.get('message','')}(多半缺 cookie)"
                    break
                items = (data.get("data", {}) or {}).get("archives") \
                    or (data.get("data", {}) or {}).get("items") or []
                if not items:
                    break
                got.extend(items)
                # seasons 翻页;series 单页 ps=100 取完即止
                if name == "seasons" and len(items) >= page_size:
                    page += 1
                    continue
                break
            if got:
                return got, None
        except urllib.error.URLError as e:
            last_err = f"[{name}] 网络错误: {e}"
        except Exception as e:
            last_err = f"[{name}] {type(e).__name__}: {e}"
    return [], last_err or "未知错误"


# ============================================================
# 主逻辑
# ============================================================
def main():
    ap = argparse.ArgumentParser(description="B站合集爬虫(安全版:输出 JSON,不覆盖 md)")
    ap.add_argument("--mid", type=int, default=DEFAULT_MID)
    ap.add_argument("--season-id", type=int, default=DEFAULT_SEASON_ID)
    ap.add_argument("--cookie", default=None,
                    help="B站 cookie(或用环境变量 BILIBILI_COOKIE)")
    ap.add_argument("--output", default=None,
                    help="输出 JSON 路径(默认 scripts/bilibili_data.json)")
    args = ap.parse_args()

    cookie = load_cookie(args.cookie)
    print(f"🕷️  抓取合集 mid={args.mid} season_id={args.season_id}")
    print(f"   cookie: {'已提供(%d 字符)' % len(cookie) if cookie else '未提供(可能被风控)'}")
    print()

    items, err = fetch_archives(args.mid, args.season_id, cookie)
    if err or not items:
        print("❌ 抓取失败:", err or "没抓到任何视频")
        print()
        print("解决:")
        print("  1. 浏览器登录 B 站 → F12 → Network → 找 api.bilibili.com 请求 → 复制 Cookie 整行")
        print("  2. BILIBILI_COOKIE='...' python3 scripts/bilibili_spider.py")
        return 1

    videos = []
    for it in items:
        title = it.get("title", "")
        bvid = it.get("bvid", "")
        videos.append({
            "bvid": bvid,
            "title": title,
            "pubdate": it.get("pubdate") or it.get("ctime"),
            "length": it.get("length"),
            "suggested_category": suggest_category(title),
            "url": f"https://www.bilibili.com/video/{bvid}/" if bvid else "",
        })
    videos.sort(key=lambda x: x.get("pubdate") or 0)

    out = Path(args.output) if args.output else Path(__file__).parent / "bilibili_data.json"
    out.write_text(json.dumps(videos, ensure_ascii=False, indent=2), encoding="utf-8")

    cats = Counter(v["suggested_category"] for v in videos)
    print(f"✅ 抓到 {len(videos)} 个视频 → {out}")
    print("   分类预览:", dict(cats))
    print()
    print("   最新 8 期(看 miniwget 讲到哪):")
    for v in videos[-8:]:
        print(f"   - [{v['suggested_category']}] {v['title']}")
        print(f"       {v['url']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
