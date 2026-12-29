using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.IO.Compression;
using System.Net;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using System.Windows.Forms;

namespace WickedUpdater
{
    sealed class ReleaseInfo
    {
        public string TagName = "";
        public string Version = "";
        public string Name = "";
        public string Body = "";
        public string HtmlUrl = "";
        public string AssetName = "";
        public string DownloadUrl = "";
        public string Sha256 = "";
    }

    static class VersionHelper
    {
        public static string Normalize(string raw)
        {
            if (string.IsNullOrEmpty(raw)) return "0.0.0";
            string s = raw.Trim();
            if (s.StartsWith("v", StringComparison.OrdinalIgnoreCase)) s = s.Substring(1);
            int dash = s.IndexOf('-');
            if (dash > 0) s = s.Substring(0, dash);
            return s.Trim();
        }

        public static bool IsNewer(string remoteRaw, string localRaw)
        {
            Version vr, vl;
            if (!Version.TryParse(PadVersion(Normalize(remoteRaw)), out vr)) return false;
            if (!Version.TryParse(PadVersion(Normalize(localRaw)), out vl)) return true;
            return vr > vl;
        }

        private static string PadVersion(string v)
        {
            string[] parts = v.Split('.');
            if (parts.Length == 1) return parts[0] + ".0.0";
            if (parts.Length == 2) return parts[0] + "." + parts[1] + ".0";
            return parts[0] + "." + parts[1] + "." + parts[2];
        }
    }

    static class GitHubApi
    {
        public const string Repo = "Xavier1940/NoRestForTheWicked-InsightMod";
        public const string ReleasesPage = "https://github.com/" + Repo + "/releases";
        private static readonly string LatestApiUrl = "https://api.github.com/repos/" + Repo + "/releases/latest";
        private static readonly string LatestRedirectUrl = "https://github.com/" + Repo + "/releases/latest";
        private static readonly string RawManifestUrl = "https://raw.githubusercontent.com/" + Repo + "/main/latest.json";
        private static readonly string JsDelivrManifestUrl = "https://cdn.jsdelivr.net/gh/" + Repo + "@main/latest.json";

        static GitHubApi()
        {
            try
            {
                ServicePointManager.SecurityProtocol = (SecurityProtocolType)3072 | (SecurityProtocolType)768 | SecurityProtocolType.Tls;
            }
            catch { }
        }

        private static string HttpGetText(string url, int timeoutMs, out string finalUrl, out string error)
        {
            finalUrl = url;
            error = null;
            try
            {
                var req = (HttpWebRequest)WebRequest.Create(url);
                req.Method = "GET";
                req.UserAgent = "WickedInsightUpdater/1.2 (Maomao-Gemini)";
                req.Accept = "application/json, text/plain, */*";
                req.Timeout = timeoutMs;
                req.ReadWriteTimeout = timeoutMs;
                req.AllowAutoRedirect = true;

                using (var resp = (HttpWebResponse)req.GetResponse())
                {
                    if (resp.ResponseUri != null) finalUrl = resp.ResponseUri.ToString();
                    using (var sr = new StreamReader(resp.GetResponseStream(), Encoding.UTF8))
                    {
                        return sr.ReadToEnd();
                    }
                }
            }
            catch (Exception ex)
            {
                error = ex.Message;
                return null;
            }
        }

        private static ReleaseInfo ParseManifestJson(string json)
        {
            if (string.IsNullOrEmpty(json)) return null;
            string tag = ExtractJsonStr(json, "tag_name");
            string ver = ExtractJsonStr(json, "version");
            if (string.IsNullOrEmpty(ver)) ver = VersionHelper.Normalize(tag);
            if (string.IsNullOrEmpty(ver) || ver == "0.0.0") return null;
            if (string.IsNullOrEmpty(tag)) tag = "v" + ver;

            var info = new ReleaseInfo();
            info.TagName = tag;
            info.Version = VersionHelper.Normalize(ver);
            info.Name = ExtractJsonStr(json, "name");
            info.Body = ExtractJsonStr(json, "body");
            info.HtmlUrl = ExtractJsonStr(json, "html_url");
            info.AssetName = ExtractJsonStr(json, "asset_name");
            info.DownloadUrl = ExtractJsonStr(json, "download_url");
            info.Sha256 = ExtractJsonStr(json, "sha256").Trim().ToLowerInvariant();
            if (string.IsNullOrEmpty(info.HtmlUrl))
                info.HtmlUrl = "https://github.com/" + Repo + "/releases/tag/" + tag;
            if (string.IsNullOrEmpty(info.AssetName))
                info.AssetName = "WickedInsightMod-" + tag + ".zip";
            if (string.IsNullOrEmpty(info.DownloadUrl))
                info.DownloadUrl = "https://github.com/" + Repo + "/releases/download/" + tag + "/" + info.AssetName;
            return info;
        }

        private static ReleaseInfo FetchViaRedirect(out string error)
        {
            error = null;
            try
            {
                var req = (HttpWebRequest)WebRequest.Create(LatestRedirectUrl);
                req.Method = "HEAD";
                req.UserAgent = "WickedInsightUpdater/1.2 (Maomao-Gemini)";
                req.Timeout = 10000;
                req.ReadWriteTimeout = 10000;
                req.AllowAutoRedirect = true;
                using (var resp = (HttpWebResponse)req.GetResponse())
                {
                    string finalUrl = resp.ResponseUri != null ? resp.ResponseUri.ToString() : "";
                    var m = Regex.Match(finalUrl, @"/releases/tag/([^/?#]+)", RegexOptions.IgnoreCase);
                    if (m.Success)
                    {
                        string tag = Uri.UnescapeDataString(m.Groups[1].Value).Trim();
                        string ver = VersionHelper.Normalize(tag);
                        if (!string.IsNullOrEmpty(ver) && ver != "0.0.0")
                        {
                            return new ReleaseInfo
                            {
                                TagName = tag,
                                Version = ver,
                                Name = "最新版本 " + tag,
                                Body = "已通过 GitHub Releases 官方页面检测到最新版本 " + tag + "。\n点击下方【立即下载并更新】即可自动完成升级。",
                                HtmlUrl = finalUrl,
                                AssetName = "WickedInsightMod-" + tag + ".zip",
                                DownloadUrl = "https://github.com/" + Repo + "/releases/download/" + tag + "/WickedInsightMod-" + tag + ".zip"
                            };
                        }
                    }
                }
                error = "未从 Releases 页面识别到版本号";
                return null;
            }
            catch (Exception ex)
            {
                error = ex.Message;
                return null;
            }
        }

        public static ReleaseInfo FetchLatest(out string error)
        {
            error = null;
            var errs = new List<string>();
            string finalUrl, e;

            // Source 1: raw.githubusercontent.com (zero rate-limit, real-time latest.json)
            string txt = HttpGetText(RawManifestUrl + "?t=" + DateTimeOffset.UtcNow.ToUnixTimeSeconds(), 7500, out finalUrl, out e);
            if (!string.IsNullOrEmpty(txt))
            {
                var info = ParseManifestJson(txt);
                if (info != null) return info;
            }
            else if (!string.IsNullOrEmpty(e)) errs.Add("Raw:" + e);

            // Source 2: GitHub Releases /latest 302 redirect (zero rate-limit, 0-second fresh)
            var redirInfo = FetchViaRedirect(out e);
            if (redirInfo != null) return redirInfo;
            if (!string.IsNullOrEmpty(e)) errs.Add("Web:" + e);

            // Source 3: Official GitHub REST API (fallback when not rate-limited)
            txt = HttpGetText(LatestApiUrl, 8000, out finalUrl, out e);
            if (!string.IsNullOrEmpty(txt))
            {
                var apiInfo = ParseReleaseJson(txt);
                if (apiInfo != null && !string.IsNullOrEmpty(apiInfo.Version) && apiInfo.Version != "0.0.0")
                    return apiInfo;
            }
            else if (!string.IsNullOrEmpty(e)) errs.Add("API:" + e);

            // Source 4: jsDelivr global CDN (CN no-VPN fallback; note CDN may cache @main briefly)
            txt = HttpGetText(JsDelivrManifestUrl + "?t=" + DateTimeOffset.UtcNow.ToUnixTimeSeconds(), 7500, out finalUrl, out e);
            if (!string.IsNullOrEmpty(txt))
            {
                var info = ParseManifestJson(txt);
                if (info != null) return info;
            }
            else if (!string.IsNullOrEmpty(e)) errs.Add("CDN:" + e);

            error = "所有更新检查通道均暂不可用：" + string.Join(" | ", errs.ToArray());
            return null;
        }

        private static string ExtractJsonStr(string json, string key)
        {
            var m = Regex.Match(json, "\"" + Regex.Escape(key) + "\"\\s*:\\s*\"((?:\\\\.|[^\"\\\\])*)\"");
            if (!m.Success) return "";
            return UnescapeJsonString(m.Groups[1].Value);
        }

        private static string UnescapeJsonString(string s)
        {
            if (string.IsNullOrEmpty(s)) return "";
            var sb = new StringBuilder(s.Length);
            for (int i = 0; i < s.Length; i++)
            {
                char c = s[i];
                if (c == '\\' && i + 1 < s.Length)
                {
                    char n = s[++i];
                    if (n == 'n') sb.Append('\n');
                    else if (n == 'r') sb.Append('\r');
                    else if (n == 't') sb.Append('\t');
                    else if (n == '"') sb.Append('"');
                    else if (n == '\\') sb.Append('\\');
                    else if (n == '/') sb.Append('/');
                    else if (n == 'u' && i + 4 < s.Length)
                    {
                        string hex = s.Substring(i + 1, 4);
                        int code;
                        if (int.TryParse(hex, System.Globalization.NumberStyles.HexNumber, null, out code))
                        {
                            sb.Append((char)code);
                            i += 4;
                        }
                    }
                    else sb.Append(n);
                }
                else sb.Append(c);
            }
            return sb.ToString();
        }

        private static ReleaseInfo ParseReleaseJson(string json)
        {
            var info = new ReleaseInfo();
            info.TagName = ExtractJsonStr(json, "tag_name");
            info.Version = VersionHelper.Normalize(info.TagName);
            info.Name = ExtractJsonStr(json, "name");
            info.Body = ExtractJsonStr(json, "body");
            info.HtmlUrl = ExtractJsonStr(json, "html_url");
            if (string.IsNullOrEmpty(info.HtmlUrl)) info.HtmlUrl = ReleasesPage;

            // Find all assets with browser_download_url
            var urlMatches = Regex.Matches(json, "\"browser_download_url\"\\s*:\\s*\"((?:\\\\.|[^\"\\\\])*)\"");
            string fallbackZip = "";
            foreach (Match m in urlMatches)
            {
                string u = UnescapeJsonString(m.Groups[1].Value);
                if (!u.EndsWith(".zip", StringComparison.OrdinalIgnoreCase)) continue;
                if (string.IsNullOrEmpty(fallbackZip)) fallbackZip = u;
                string decoded = Uri.UnescapeDataString(u);
                if (decoded.IndexOf("修改器", StringComparison.OrdinalIgnoreCase) >= 0 ||
                    decoded.IndexOf("Insight", StringComparison.OrdinalIgnoreCase) >= 0 ||
                    decoded.IndexOf("Trainer", StringComparison.OrdinalIgnoreCase) >= 0)
                {
                    info.DownloadUrl = u;
                    info.AssetName = Path.GetFileName(decoded);
                    break;
                }
            }
            if (string.IsNullOrEmpty(info.DownloadUrl) && !string.IsNullOrEmpty(fallbackZip))
            {
                info.DownloadUrl = fallbackZip;
                info.AssetName = Path.GetFileName(Uri.UnescapeDataString(fallbackZip));
            }
            return info;
        }

        public static bool DownloadWithFallback(string rawUrl, string destPath, Action<int, string> onProgress, out string error)
        {
            error = null;
            string[] candidates = new[]
            {
                rawUrl,
                "https://gh-proxy.org/" + rawUrl,
                "https://ghfast.top/" + rawUrl,
                "https://gh-proxy.com/" + rawUrl
            };

            string lastErr = "";
            for (int i = 0; i < candidates.Length; i++)
            {
                string url = candidates[i];
                string label = i == 0 ? "直连 GitHub 下载中..." : ("直连超时，尝试加速线路 " + i + " 下载中...");
                if (onProgress != null) onProgress(5, label);
                try
                {
                    var req = (HttpWebRequest)WebRequest.Create(url);
                    req.Method = "GET";
                    req.UserAgent = "WickedInsightUpdater/1.0";
                    req.Timeout = 15000;
                    req.ReadWriteTimeout = 20000;
                    req.AllowAutoRedirect = true;

                    using (var resp = (HttpWebResponse)req.GetResponse())
                    using (var st = resp.GetResponseStream())
                    using (var fs = new FileStream(destPath, FileMode.Create, FileAccess.Write, FileShare.None))
                    {
                        long total = resp.ContentLength;
                        byte[] buf = new byte[32768];
                        long readTotal = 0;
                        int n;
                        while ((n = st.Read(buf, 0, buf.Length)) > 0)
                        {
                            fs.Write(buf, 0, n);
                            readTotal += n;
                            if (total > 0 && onProgress != null)
                            {
                                int pct = (int)Math.Min(95, Math.Max(5, (readTotal * 90) / total + 5));
                                onProgress(pct, string.Format("{0} ({1:0.0} / {2:0.0} MB)", label, readTotal / 1048576.0, total / 1048576.0));
                            }
                            else if (onProgress != null)
                            {
                                onProgress(50, string.Format("{0} ({1:0.0} MB)", label, readTotal / 1048576.0));
                            }
                        }
                    }

                    var fi = new FileInfo(destPath);
                    if (fi.Exists && fi.Length > 1024)
                    {
                        if (onProgress != null) onProgress(100, "下载完成，校验压缩包...");
                        return true;
                    }
                    lastErr = "下载的文件过小或损坏";
                }
                catch (Exception ex)
                {
                    lastErr = ex.Message;
                }
            }
            error = "所有下载线路均失败：" + lastErr;
            return false;
        }
    }

    static class NativeWin32
    {
        public static readonly IntPtr HWND_TOPMOST = new IntPtr(-1);
        public const uint SWP_NOMOVE = 0x0002;
        public const uint SWP_NOSIZE = 0x0001;
        public const uint SWP_SHOWWINDOW = 0x0040;
        public const int SW_RESTORE = 9;

        [DllImport("user32.dll", SetLastError = true)]
        public static extern bool SetWindowPos(IntPtr hWnd, IntPtr hWndInsertAfter, int X, int Y, int cx, int cy, uint uFlags);

        [DllImport("user32.dll")]
        public static extern bool SetForegroundWindow(IntPtr hWnd);

        [DllImport("user32.dll")]
        public static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);

        [DllImport("user32.dll")]
        public static extern bool BringWindowToTop(IntPtr hWnd);

        [DllImport("user32.dll")]
        public static extern IntPtr GetForegroundWindow();

        [DllImport("user32.dll")]
        public static extern uint GetWindowThreadProcessId(IntPtr hWnd, out uint lpdwProcessId);

        [DllImport("kernel32.dll")]
        public static extern uint GetCurrentThreadId();

        [DllImport("user32.dll")]
        public static extern bool AttachThreadInput(uint idAttach, uint idAttachTo, bool fAttach);

        public static void ForceTopMostAndActivate(IntPtr hwnd)
        {
            if (hwnd == IntPtr.Zero) return;
            try
            {
                ShowWindow(hwnd, SW_RESTORE);
                IntPtr fg = GetForegroundWindow();
                uint fgPid;
                uint fgTid = fg != IntPtr.Zero ? GetWindowThreadProcessId(fg, out fgPid) : 0;
                uint curTid = GetCurrentThreadId();
                bool attached = false;
                if (fgTid != 0 && fgTid != curTid)
                {
                    attached = AttachThreadInput(curTid, fgTid, true);
                }
                SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
                BringWindowToTop(hwnd);
                SetForegroundWindow(hwnd);
                if (attached)
                {
                    AttachThreadInput(curTid, fgTid, false);
                }
            }
            catch { }
        }
    }

    sealed class UpdaterForm : Form
    {
        private readonly string _appDir;
        private readonly string _localVersion;
        private readonly int _gamePid;
        private readonly bool _crashRecovery;
        private ReleaseInfo _release;
        private string _initialError;

        private Label _lblTitle;
        private Label _lblStatus;
        private TextBox _txtNotes;
        private ProgressBar _progress;
        private Button _btnUpdate;
        private Button _btnDisableMod;
        private Button _btnOpenWeb;
        private Button _btnClose;
        private bool _busy;

        public UpdaterForm(string appDir, string localVersion, int gamePid, bool crashRecovery, ReleaseInfo preloaded, string preError)
        {
            _appDir = appDir;
            _localVersion = localVersion;
            _gamePid = gamePid;
            _crashRecovery = crashRecovery;
            _release = preloaded;
            _initialError = preError;

            Text = crashRecovery
                ? "《恶意不息》修改器 · 崩溃自救与自动更新"
                : "《恶意不息》修改器 · 自动更新工具";
            ClientSize = new Size(560, 410);
            FormBorderStyle = FormBorderStyle.FixedDialog;
            MaximizeBox = false;
            StartPosition = FormStartPosition.CenterScreen;
            BackColor = Color.FromArgb(14, 18, 24);
            ForeColor = Color.FromArgb(232, 224, 206);
            Font = new Font("Microsoft YaHei UI", 9.5f);
            TopMost = true;

            BuildUi();

            Shown += (s, e) =>
            {
                TopMost = true;
                Activate();
                BringToFront();
                NativeWin32.ForceTopMostAndActivate(Handle);
                // Re-assert HWND_TOPMOST briefly so fullscreen/borderless game or overlay never buries the updater
                int pulses = 0;
                var topTimer = new System.Windows.Forms.Timer { Interval = 400 };
                topTimer.Tick += (ts, te) =>
                {
                    pulses++;
                    if (IsDisposed || !Visible || pulses > 6)
                    {
                        topTimer.Stop();
                        topTimer.Dispose();
                        return;
                    }
                    NativeWin32.SetWindowPos(Handle, NativeWin32.HWND_TOPMOST, 0, 0, 0, 0,
                        NativeWin32.SWP_NOMOVE | NativeWin32.SWP_NOSIZE | NativeWin32.SWP_SHOWWINDOW);
                };
                topTimer.Start();
            };

            Load += (s, e) =>
            {
                if (_release != null || !string.IsNullOrEmpty(_initialError))
                {
                    ApplyCheckResult(_release, _initialError);
                }
                else
                {
                    StartAsyncCheck();
                }
            };
        }

        private void BuildUi()
        {
            _lblTitle = new Label
            {
                Text = _crashRecovery
                    ? "⚠ 检测到游戏启动异常退出（崩溃保护已接管）"
                    : "✦ 恶意不息 · 塞利姆典籍工坊 自动更新",
                ForeColor = _crashRecovery ? Color.FromArgb(255, 166, 98) : Color.FromArgb(240, 212, 146),
                Font = new Font("Microsoft YaHei UI", 12.5f, FontStyle.Bold),
                AutoSize = false,
                Bounds = new Rectangle(22, 18, 516, 30)
            };

            _lblStatus = new Label
            {
                Text = "当前版本：v" + _localVersion + "  |  正在连接 GitHub 检查最新版本...",
                ForeColor = Color.FromArgb(200, 210, 222),
                AutoSize = false,
                Bounds = new Rectangle(22, 54, 516, 44)
            };

            _txtNotes = new TextBox
            {
                Multiline = true,
                ReadOnly = true,
                ScrollBars = ScrollBars.Vertical,
                BackColor = Color.FromArgb(20, 25, 34),
                ForeColor = Color.FromArgb(214, 218, 226),
                BorderStyle = BorderStyle.FixedSingle,
                Font = new Font("Microsoft YaHei UI", 9f),
                Bounds = new Rectangle(22, 106, 516, 196),
                Text = _crashRecovery
                    ? "系统监测到《恶意不息》在启动 45 秒内异常退出，这通常是因为 Steam 刚推送了游戏更新，导致旧版修改器暂不兼容。\r\n\r\n正在查询 GitHub 是否有新版修复补丁..."
                    : "正在获取 GitHub 最新版本更新说明...\r\n仓库：https://github.com/" + GitHubApi.Repo
            };

            _progress = new ProgressBar
            {
                Minimum = 0,
                Maximum = 100,
                Value = 0,
                Style = ProgressBarStyle.Continuous,
                Bounds = new Rectangle(22, 314, 516, 16)
            };

            _btnUpdate = MakeBtn("立即下载并更新", Color.FromArgb(182, 132, 58), Color.White, new Rectangle(22, 346, 152, 40));
            _btnUpdate.Enabled = false;
            _btnUpdate.Click += (s, e) => BeginDownloadAndApply();

            _btnDisableMod = MakeBtn("暂时禁用修改器", Color.FromArgb(128, 54, 54), Color.White, new Rectangle(184, 346, 134, 40));
            _btnDisableMod.Visible = _crashRecovery;
            _btnDisableMod.Click += (s, e) => DisableModSafely();

            _btnOpenWeb = MakeBtn("打开 GitHub", Color.FromArgb(40, 48, 62), Color.FromArgb(224, 228, 236), new Rectangle(328, 346, 112, 40));
            _btnOpenWeb.Click += (s, e) =>
            {
                try { Process.Start(_release != null && !string.IsNullOrEmpty(_release.HtmlUrl) ? _release.HtmlUrl : GitHubApi.ReleasesPage); } catch { }
            };

            _btnClose = MakeBtn("关闭", Color.FromArgb(34, 40, 52), Color.FromArgb(196, 204, 216), new Rectangle(450, 346, 88, 40));
            _btnClose.Click += (s, e) => { if (!_busy) Close(); };

            Controls.AddRange(new Control[] { _lblTitle, _lblStatus, _txtNotes, _progress, _btnUpdate, _btnDisableMod, _btnOpenWeb, _btnClose });
        }

        private static Button MakeBtn(string text, Color bg, Color fg, Rectangle bounds)
        {
            var b = new Button
            {
                Text = text,
                BackColor = bg,
                ForeColor = fg,
                FlatStyle = FlatStyle.Flat,
                Font = new Font("Microsoft YaHei UI", 9.5f, FontStyle.Bold),
                Bounds = bounds,
                Cursor = Cursors.Hand
            };
            b.FlatAppearance.BorderSize = 0;
            return b;
        }

        private void StartAsyncCheck()
        {
            _progress.Style = ProgressBarStyle.Marquee;
            ThreadPool.QueueUserWorkItem(_ =>
            {
                string err;
                var rel = GitHubApi.FetchLatest(out err);
                try { BeginInvoke((Action)(() => ApplyCheckResult(rel, err))); } catch { }
            });
        }

        private void ApplyCheckResult(ReleaseInfo rel, string err)
        {
            _progress.Style = ProgressBarStyle.Continuous;
            _progress.Value = 0;
            _release = rel;

            if (!string.IsNullOrEmpty(err) || rel == null)
            {
                _lblStatus.Text = "当前版本：v" + _localVersion + "  |  " + (err ?? "未能获取最新版本信息");
                if (_crashRecovery)
                {
                    _txtNotes.Text = "游戏启动后异常退出，且当前无法连接到 GitHub 检查更新：\r\n" + (err ?? "") +
                        "\r\n\r\n建议操作：\r\n1. 点击【暂时禁用修改器】先恢复纯净原版正常进入游戏；\r\n2. 稍后检查网络或打开 GitHub 页面手动下载新版。";
                }
                else
                {
                    _txtNotes.Text = "无法连接 GitHub API：\r\n" + (err ?? "") + "\r\n\r\n你可以点击「打开 GitHub」手动查看最新 Release。";
                }
                return;
            }

            bool hasUpdate = VersionHelper.IsNewer(rel.Version, _localVersion);
            if (hasUpdate)
            {
                _lblStatus.Text = string.Format("当前版本：v{0}  →  发现新版本：v{1}（可一键自动更新）", _localVersion, rel.Version);
                _lblStatus.ForeColor = Color.FromArgb(120, 232, 168);
                string header = _crashRecovery
                    ? "🎉 好消息！GitHub 已发布新版修改器 v" + rel.Version + "，大概率已修复游戏更新导致的崩溃！\r\n点击下方【立即下载并更新】即可自动完成替换。\r\n\r\n"
                    : "发现新版本：" + (string.IsNullOrEmpty(rel.Name) ? rel.TagName : rel.Name) + "\r\n";
                _txtNotes.Text = header + "=== 更新日志 ===\r\n" + (string.IsNullOrEmpty(rel.Body) ? "（详见 GitHub Release 页面）" : rel.Body.Replace("\r\n", "\n").Replace("\n", "\r\n"));
                _btnUpdate.Enabled = !string.IsNullOrEmpty(rel.DownloadUrl);
                if (string.IsNullOrEmpty(rel.DownloadUrl))
                {
                    _lblStatus.Text += "（未找到 zip 附件，请点打开 GitHub）";
                }
            }
            else
            {
                _lblStatus.Text = string.Format("当前版本：v{0}  |  已是 GitHub 最新版本（最新：v{1}）", _localVersion, rel.Version);
                if (_crashRecovery)
                {
                    _txtNotes.Text = "⚠️ 检测到游戏启动异常退出，但 GitHub 目前最新仍是 v" + rel.Version + "（可能游戏刚热更，新版补丁尚未发布）。\r\n\r\n建议先点击下方【暂时禁用修改器】把修改器暂时关闭以正常游玩原版，等新版发布后再双击「检查更新.bat」一键升级！\r\n\r\n你也可以点击【重新覆盖安装】来修复损坏的 Mod 文件。";
                    _btnUpdate.Text = "重新覆盖安装";
                    _btnUpdate.Enabled = !string.IsNullOrEmpty(rel.DownloadUrl);
                }
                else
                {
                    _txtNotes.Text = "你当前的修改器已经是最新版本（v" + _localVersion + "），无需更新！\r\n\r\n=== 当前版本说明 ===\r\n" +
                        (string.IsNullOrEmpty(rel.Body) ? "（无附加说明）" : rel.Body.Replace("\r\n", "\n").Replace("\n", "\r\n"));
                    _btnUpdate.Text = "重新下载覆盖";
                    _btnUpdate.Enabled = !string.IsNullOrEmpty(rel.DownloadUrl);
                }
            }
        }

        private void DisableModSafely()
        {
            try
            {
                KillProcessByName("WickedTrainerOverlay");
                string dll = Path.Combine(_appDir, "WickedInsightMod.dll");
                string dllDis = Path.Combine(_appDir, "WickedInsightMod.dll.disabled");
                if (File.Exists(dll))
                {
                    if (File.Exists(dllDis)) File.Delete(dllDis);
                    File.Move(dll, dllDis);
                }
                bool hasOtherPatch = File.Exists(Path.Combine(_appDir, "WickedDifficultyLock.dll")) ||
                                     File.Exists(Path.Combine(_appDir, "WickedInfiniteLives.dll"));
                if (!hasOtherPatch)
                {
                    string hid = Path.Combine(_appDir, "hid.dll");
                    string hidDis = Path.Combine(_appDir, "hid.dll.disabled");
                    if (File.Exists(hid))
                    {
                        if (File.Exists(hidDis)) File.Delete(hidDis);
                        File.Move(hid, hidDis);
                    }
                    // Also disable our own legacy v1.0.0 version.dll if present (NEVER touch third-party version.dll like nrfw-zh!)
                    string ver = Path.Combine(_appDir, "version.dll");
                    if (IsOwnLegacyVersionDll(ver))
                    {
                        string verDis = Path.Combine(_appDir, "version.dll.disabled");
                        if (File.Exists(verDis)) File.Delete(verDis);
                        File.Move(ver, verDis);
                    }
                }
                MessageBox.Show(this, "已暂时禁用修改器！现在可以正常启动原版《恶意不息》了。\r\n\r\n等新版发布后，双击游戏根目录里的「检查更新.bat」即可自动下载并重新启用！",
                    "已禁用修改器", MessageBoxButtons.OK, MessageBoxIcon.Information);
                Close();
            }
            catch (Exception ex)
            {
                MessageBox.Show(this, "禁用失败（请先确保游戏进程已完全退出）：\r\n" + ex.Message, "错误", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private static bool IsGameRunning()
        {
            try { return Process.GetProcessesByName("NoRestForTheWicked").Length > 0; }
            catch { return false; }
        }

        private static void KillProcessByName(string name)
        {
            try
            {
                foreach (var p in Process.GetProcessesByName(name))
                {
                    try { p.Kill(); p.WaitForExit(3000); } catch { }
                }
            }
            catch { }
        }

        private void BeginDownloadAndApply()
        {
            if (_busy || _release == null || string.IsNullOrEmpty(_release.DownloadUrl)) return;
            _busy = true;
            _btnUpdate.Enabled = false;
            _btnDisableMod.Enabled = false;
            _btnClose.Enabled = false;

            string dlUrl = _release.DownloadUrl;
            string newVer = _release.Version;
            string expectedSha256 = (_release.Sha256 ?? "").Trim().ToLowerInvariant();

            ThreadPool.QueueUserWorkItem(_ =>
            {
                string tmpRoot = Path.Combine(Path.GetTempPath(), "WickedModUpdate_" + Guid.NewGuid().ToString("N").Substring(0, 8));
                string zipPath = Path.Combine(tmpRoot, "update.zip");
                string extDir = Path.Combine(tmpRoot, "extracted");
                string backupDir = Path.Combine(tmpRoot, "backup");
                var backedUpFiles = new List<string>();
                var newlyCreatedFiles = new List<string>();
                string deferredSelfNew = null;
                try
                {
                    Directory.CreateDirectory(tmpRoot);
                    string dlErr;
                    bool ok = GitHubApi.DownloadWithFallback(dlUrl, zipPath, (pct, msg) =>
                    {
                        try
                        {
                            BeginInvoke((Action)(() =>
                            {
                                _progress.Value = Math.Min(100, Math.Max(0, pct));
                                _lblStatus.Text = msg;
                            }));
                        }
                        catch { }
                    }, out dlErr);

                    if (!ok)
                    {
                        FinishWithError(dlErr);
                        return;
                    }

                    // P0-2: Verify SHA256 integrity before extracting or touching any game file
                    if (!string.IsNullOrEmpty(expectedSha256))
                    {
                        Invoke((Action)(() => _lblStatus.Text = "正在校验更新包 SHA256 完整性..."));
                        string actualSha256 = ComputeFileSha256(zipPath);
                        if (!actualSha256.Equals(expectedSha256, StringComparison.OrdinalIgnoreCase))
                        {
                            TryDelete(zipPath);
                            FinishWithError("更新包 SHA256 校验失败，已拒绝安装（当前游戏目录未被改动）！\r\n期望：" + expectedSha256 + "\r\n实际：" + actualSha256);
                            return;
                        }
                    }

                    // P0-2: Safe Zip extraction with Zip-Slip path traversal protection
                    Directory.CreateDirectory(extDir);
                    SafeExtractZip(zipPath, extDir);

                    // Find actual root containing WickedInsightMod.dll or version.dll
                    string payloadRoot = FindPayloadRoot(extDir);

                    // Ensure game is closed before replacing locked DLLs
                    if (IsGameRunning())
                    {
                        DialogResult dr = DialogResult.Cancel;
                        Invoke((Action)(() =>
                        {
                            dr = MessageBox.Show(this,
                                "新版更新包已下载完成！\r\n\r\n检测到《恶意不息》仍在运行（DLL 文件被占用无法直接覆盖）。\r\n• 点击【是】：立即结束游戏进程并完成更新\r\n• 点击【否】：等待你自己退出游戏后再自动继续\r\n• 点击【取消】：取消本次更新",
                                "需要关闭游戏以完成更新", MessageBoxButtons.YesNoCancel, MessageBoxIcon.Question);
                        }));

                        if (dr == DialogResult.Cancel)
                        {
                            FinishWithError("用户取消了更新（游戏未退出）。");
                            return;
                        }
                        if (dr == DialogResult.Yes)
                        {
                            KillProcessByName("WickedTrainerOverlay");
                            KillProcessByName("NoRestForTheWicked");
                            Thread.Sleep(1500);
                        }
                        else
                        {
                            Invoke((Action)(() => _lblStatus.Text = "正在等待《恶意不息》退出，退出后将自动完成替换..."));
                            for (int w = 0; w < 180 && IsGameRunning(); w++)
                            {
                                Thread.Sleep(1000);
                            }
                            if (IsGameRunning())
                            {
                                FinishWithError("等待游戏退出超时，请先关闭游戏再重试更新。");
                                return;
                            }
                        }
                    }

                    KillProcessByName("WickedTrainerOverlay");
                    Thread.Sleep(400);

                    // Clean disabled markers if updating from disabled state
                    TryDelete(Path.Combine(_appDir, "WickedInsightMod.dll.disabled"));
                    TryDelete(Path.Combine(_appDir, "hid.dll.disabled"));

                    // If migrating from our old v1.0.0 (version.dll) to v1.1.0+ (hid.dll), safely remove ONLY our own old version.dll
                    // so third-party version.dll mods (e.g. nrfw-zh Chinese patch, MelonLoader) are NEVER overwritten or touched!
                    bool pkgHasHid = File.Exists(Path.Combine(payloadRoot, "hid.dll"));
                    if (pkgHasHid)
                    {
                        string oldVer = Path.Combine(_appDir, "version.dll");
                        if (IsOwnLegacyVersionDll(oldVer)) TryDelete(oldVer);
                        string oldVerDis = Path.Combine(_appDir, "version.dll.disabled");
                        if (IsOwnLegacyVersionDll(oldVerDis)) TryDelete(oldVerDis);
                    }

                    string selfExeName = Path.GetFileName(Application.ExecutablePath);
                    Directory.CreateDirectory(backupDir);

                    // P0-2: Strict whitelist of allowed release files (NEVER touch WickedBuilds.json or third-party DLLs)
                    var allowedFiles = new HashSet<string>(StringComparer.OrdinalIgnoreCase)
                    {
                        "hid.dll",
                        "WickedInsightMod.dll",
                        "WickedTrainerOverlay.exe",
                        "WickedTrainerUI.html",
                        "WickedUpdater.exe",
                        "version.txt",
                        "使用说明.txt",
                        "开关修改器.bat",
                        "检查更新.bat"
                    };

                    var pendingCopies = new List<KeyValuePair<string, string>>();
                    foreach (string srcFile in Directory.GetFiles(payloadRoot, "*", SearchOption.TopDirectoryOnly))
                    {
                        string fname = Path.GetFileName(srcFile);
                        if (!allowedFiles.Contains(fname)) continue;
                        if (fname.Equals("WickedBuilds.json", StringComparison.OrdinalIgnoreCase)) continue;
                        pendingCopies.Add(new KeyValuePair<string, string>(srcFile, fname));
                    }

                    if (pendingCopies.Count == 0)
                    {
                        throw new InvalidOperationException("更新包中未找到合法的修改器白名单文件，已中止安装。");
                    }

                    // Step A: Back up existing target files before overwriting so any failure can cleanly roll back
                    foreach (var pair in pendingCopies)
                    {
                        string fname = pair.Value;
                        if (fname.Equals(selfExeName, StringComparison.OrdinalIgnoreCase)) continue;
                        string dstFile = Path.Combine(_appDir, fname);
                        if (File.Exists(dstFile))
                        {
                            File.Copy(dstFile, Path.Combine(backupDir, fname), true);
                            backedUpFiles.Add(fname);
                        }
                    }

                    // Step B: Copy whitelisted files into game directory
                    foreach (var pair in pendingCopies)
                    {
                        string srcFile = pair.Key;
                        string fname = pair.Value;
                        string dstFile = Path.Combine(_appDir, fname);
                        if (fname.Equals(selfExeName, StringComparison.OrdinalIgnoreCase))
                        {
                            deferredSelfNew = dstFile + ".new";
                            File.Copy(srcFile, deferredSelfNew, true);
                        }
                        else
                        {
                            bool existed = File.Exists(dstFile);
                            File.Copy(srcFile, dstFile, true);
                            if (!existed) newlyCreatedFiles.Add(fname);
                        }
                    }

                    // Write updated version.txt
                    if (!string.IsNullOrEmpty(newVer))
                    {
                        string verPath = Path.Combine(_appDir, "version.txt");
                        if (!backedUpFiles.Contains("version.txt") && File.Exists(verPath))
                        {
                            File.Copy(verPath, Path.Combine(backupDir, "version.txt"), true);
                            backedUpFiles.Add("version.txt");
                        }
                        File.WriteAllText(verPath, newVer + "\r\n", Encoding.UTF8);
                    }

                    // If WickedUpdater.exe itself had an update, spawn a tiny deferred swap script on exit
                    if (!string.IsNullOrEmpty(deferredSelfNew) && File.Exists(deferredSelfNew))
                    {
                        string swapBat = Path.Combine(Path.GetTempPath(), "wicked_swap_" + Guid.NewGuid().ToString("N").Substring(0, 6) + ".cmd");
                        string selfPath = Path.Combine(_appDir, selfExeName);
                        string batText =
                            "@echo off\r\n" +
                            "ping 127.0.0.1 -n 2 >nul\r\n" +
                            "move /y \"" + deferredSelfNew + "\" \"" + selfPath + "\" >nul 2>&1\r\n" +
                            "del \"%~f0\" >nul 2>&1\r\n";
                        File.WriteAllText(swapBat, batText, Encoding.Default);
                        Process.Start(new ProcessStartInfo
                        {
                            FileName = "cmd.exe",
                            Arguments = "/c \"" + swapBat + "\"",
                            WindowStyle = ProcessWindowStyle.Hidden,
                            CreateNoWindow = true,
                            UseShellExecute = false
                        });
                    }

                    Invoke((Action)(() =>
                    {
                        _progress.Value = 100;
                        _lblStatus.Text = "✅ 已成功更新至 v" + newVer + "！";
                        MessageBox.Show(this,
                            "🎉 更新完成！已升级至最新版本 v" + newVer + "（你的个人 BD 存档 WickedBuilds.json 已完整保留）。\r\n\r\n现在可以重新启动《恶意不息》体验新版修改器啦！",
                            "更新成功", MessageBoxButtons.OK, MessageBoxIcon.Information);
                        _busy = false;
                        Close();
                    }));
                }
                catch (Exception ex)
                {
                    // P0-2: Roll back any partially copied files from backup on error
                    try
                    {
                        if (!string.IsNullOrEmpty(deferredSelfNew)) TryDelete(deferredSelfNew);
                        foreach (string created in newlyCreatedFiles)
                        {
                            TryDelete(Path.Combine(_appDir, created));
                        }
                        foreach (string fname in backedUpFiles)
                        {
                            string bak = Path.Combine(backupDir, fname);
                            if (File.Exists(bak))
                            {
                                File.Copy(bak, Path.Combine(_appDir, fname), true);
                            }
                        }
                    }
                    catch { }
                    FinishWithError("安装更新时出错（已自动回滚原文件）：" + ex.Message);
                }
                finally
                {
                    try { if (Directory.Exists(tmpRoot)) Directory.Delete(tmpRoot, true); } catch { }
                }
            });
        }

        private static string ComputeFileSha256(string path)
        {
            using (var sha = SHA256.Create())
            using (var fs = File.OpenRead(path))
            {
                byte[] hash = sha.ComputeHash(fs);
                var sb = new StringBuilder(hash.Length * 2);
                for (int i = 0; i < hash.Length; i++) sb.Append(hash[i].ToString("x2"));
                return sb.ToString();
            }
        }

        private static void SafeExtractZip(string zipPath, string destDir)
        {
            string fullDest = Path.GetFullPath(destDir);
            if (!fullDest.EndsWith(Path.DirectorySeparatorChar.ToString()))
                fullDest += Path.DirectorySeparatorChar;

            using (var archive = ZipFile.OpenRead(zipPath))
            {
                foreach (var entry in archive.Entries)
                {
                    string rawName = entry.FullName ?? "";
                    if (string.IsNullOrEmpty(rawName)) continue;
                    if (rawName.IndexOf(':') >= 0 || Path.IsPathRooted(rawName))
                        throw new InvalidOperationException("更新包包含非法绝对路径条目（" + rawName + "），已拒绝解压。");

                    string norm = rawName.Replace('/', Path.DirectorySeparatorChar);
                    string[] parts = norm.Split(new[] { Path.DirectorySeparatorChar }, StringSplitOptions.RemoveEmptyEntries);
                    foreach (string seg in parts)
                    {
                        if (seg == "..")
                            throw new InvalidOperationException("更新包包含目录穿越条目（" + rawName + "），已拒绝解压。");
                    }

                    string targetPath = Path.GetFullPath(Path.Combine(fullDest, norm));
                    if (!targetPath.StartsWith(fullDest, StringComparison.OrdinalIgnoreCase))
                        throw new InvalidOperationException("更新包条目路径越界（" + rawName + "），已拒绝解压。");

                    if (rawName.EndsWith("/") || rawName.EndsWith("\\"))
                    {
                        Directory.CreateDirectory(targetPath);
                    }
                    else
                    {
                        string parentDir = Path.GetDirectoryName(targetPath);
                        if (!string.IsNullOrEmpty(parentDir)) Directory.CreateDirectory(parentDir);
                        entry.ExtractToFile(targetPath, true);
                    }
                }
            }
        }

        private static string FindPayloadRoot(string extDir)
        {
            if (File.Exists(Path.Combine(extDir, "WickedInsightMod.dll")) || File.Exists(Path.Combine(extDir, "hid.dll")))
                return extDir;
            foreach (string sub in Directory.GetDirectories(extDir, "*", SearchOption.AllDirectories))
            {
                if (File.Exists(Path.Combine(sub, "WickedInsightMod.dll")) || File.Exists(Path.Combine(sub, "hid.dll")))
                    return sub;
            }
            return extDir;
        }

        private static void TryDelete(string p)
        {
            try { if (File.Exists(p)) File.Delete(p); } catch { }
        }

        private static bool IsOwnLegacyVersionDll(string path)
        {
            try
            {
                if (!File.Exists(path)) return false;
                var fi = new FileInfo(path);
                if (fi.Length > 262144) return false; // our tiny proxy is ~18KB
                byte[] bytes = File.ReadAllBytes(path);
                string ascii = Encoding.ASCII.GetString(bytes);
                return ascii.IndexOf("WickedInsightMod.dll", StringComparison.Ordinal) >= 0;
            }
            catch { return false; }
        }

        private void FinishWithError(string msg)
        {
            try
            {
                BeginInvoke((Action)(() =>
                {
                    _busy = false;
                    _btnUpdate.Enabled = true;
                    _btnDisableMod.Enabled = true;
                    _btnClose.Enabled = true;
                    _lblStatus.Text = "❌ " + msg;
                    MessageBox.Show(this, msg, "更新未完成", MessageBoxButtons.OK, MessageBoxIcon.Warning);
                }));
            }
            catch { }
        }
    }

    static class Program
    {
        private static string ReadLocalVersion(string dir)
        {
            try
            {
                string p = Path.Combine(dir, "version.txt");
                if (File.Exists(p))
                {
                    string v = VersionHelper.Normalize(File.ReadAllText(p, Encoding.UTF8));
                    if (!string.IsNullOrEmpty(v) && v != "0.0.0") return v;
                }
            }
            catch { }
            return "1.3.1";
        }

        private static void RunSingleInstanceUi(string appDir, string localVer, int gamePid, bool crashRecovery, ReleaseInfo preloaded, string preError)
        {
            bool createdUi;
            using (var uiMtx = new Mutex(true, "Local\\WickedInsightUpdaterUI", out createdUi))
            {
                if (!createdUi)
                {
                    // Another updater window is already open: bring it to the absolute front instead of spawning duplicates!
                    try
                    {
                        int myPid = Process.GetCurrentProcess().Id;
                        foreach (var p in Process.GetProcessesByName("WickedUpdater"))
                        {
                            if (p.Id == myPid) continue;
                            if (p.MainWindowHandle != IntPtr.Zero)
                            {
                                NativeWin32.ForceTopMostAndActivate(p.MainWindowHandle);
                                break;
                            }
                        }
                    }
                    catch { }
                    return;
                }
                Application.Run(new UpdaterForm(appDir, localVer, gamePid, crashRecovery, preloaded, preError));
            }
        }

        private static void WriteUpdateStatusJson(string dir, string localVer, ReleaseInfo rel, string err)
        {
            try
            {
                bool hasUpd = (rel != null) && VersionHelper.IsNewer(rel.Version, localVer);
                string json = string.Format(
                    "{{\"checkedAt\":\"{0}\",\"localVersion\":\"{1}\",\"latestVersion\":\"{2}\",\"hasUpdate\":{3},\"htmlUrl\":\"{4}\",\"error\":\"{5}\"}}",
                    DateTime.Now.ToString("yyyy-MM-dd HH:mm:ss"),
                    localVer,
                    rel != null ? rel.Version : "",
                    hasUpd ? "true" : "false",
                    rel != null ? rel.HtmlUrl.Replace("\"", "") : GitHubApi.ReleasesPage,
                    (err ?? "").Replace("\\", "\\\\").Replace("\"", "'").Replace("\r", "").Replace("\n", " "));
                File.WriteAllText(Path.Combine(dir, "WickedUpdateStatus.json"), json, Encoding.UTF8);
            }
            catch { }
        }

        [STAThread]
        static void Main(string[] args)
        {
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);

            bool watchdog = false;
            int gamePid = 0;
            for (int i = 0; i < args.Length; i++)
            {
                if (args[i] == "--watchdog") watchdog = true;
                else if (args[i] == "--pid" && i + 1 < args.Length) int.TryParse(args[++i], out gamePid);
            }

            string appDir = Path.GetDirectoryName(Application.ExecutablePath) ?? Environment.CurrentDirectory;
            string localVer = ReadLocalVersion(appDir);

            if (watchdog && gamePid > 0)
            {
                bool createdNew;
                using (var mtx = new Mutex(true, "Local\\WickedInsightUpdaterWatchdog_" + gamePid, out createdNew))
                {
                    if (!createdNew) return;

                    // Start background GitHub check right away
                    ReleaseInfo rel = null;
                    string err = null;
                    var checkDone = new ManualResetEvent(false);
                    ThreadPool.QueueUserWorkItem(_ =>
                    {
                        rel = GitHubApi.FetchLatest(out err);
                        WriteUpdateStatusJson(appDir, localVer, rel, err);
                        checkDone.Set();
                    });

                    // Monitor the game for the critical 25-second startup window
                    Stopwatch sw = Stopwatch.StartNew();
                    bool crashedEarly = false;
                    int exitCode = 0;

                    while (sw.ElapsedMilliseconds < 25000)
                    {
                        try
                        {
                            var proc = Process.GetProcessById(gamePid);
                            if (proc == null || proc.HasExited)
                            {
                                try { exitCode = proc != null ? proc.ExitCode : -1; } catch { exitCode = -1; }
                                if (sw.ElapsedMilliseconds < 25000)
                                {
                                    crashedEarly = true;
                                }
                                break;
                            }
                        }
                        catch
                        {
                            crashedEarly = true;
                            break;
                        }
                        Thread.Sleep(1000);
                    }

                    // Wait briefly for GitHub check to complete
                    checkDone.WaitOne(7000);

                    if (crashedEarly)
                    {
                        // Keep updater process alive and open Crash Recovery + Auto-Update window!
                        RunSingleInstanceUi(appDir, localVer, gamePid, true, rel, err);
                        return;
                    }

                    // Game launched cleanly! If a newer version exists on GitHub, prompt user once.
                    if (rel != null && VersionHelper.IsNewer(rel.Version, localVer))
                    {
                        RunSingleInstanceUi(appDir, localVer, gamePid, false, rel, err);
                    }
                    return;
                }
            }

            // Manual / --apply launch
            RunSingleInstanceUi(appDir, localVer, gamePid, false, null, null);
        }
    }
}
