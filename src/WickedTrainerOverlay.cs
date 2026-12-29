using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Net;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows.Forms;
using Microsoft.Win32;

namespace WickedTrainerOverlay
{
    [StructLayout(LayoutKind.Sequential)]
    struct RECT { public int Left, Top, Right, Bottom; }

    [StructLayout(LayoutKind.Sequential)]
    struct COREWEBVIEW2_COLOR { public byte A, R, G, B; }

    [ComImport, Guid("4e8a3389-c9d8-4bd2-b6b5-124fee6cc14d"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler
    {
        [PreserveSig] int Invoke(int errorCode, [MarshalAs(UnmanagedType.Interface)] ICoreWebView2Environment result);
    }

    [ComImport, Guid("6c4819f3-c9b7-4260-8127-c9f5bde7f68c"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2CreateCoreWebView2ControllerCompletedHandler
    {
        [PreserveSig] int Invoke(int errorCode, [MarshalAs(UnmanagedType.Interface)] ICoreWebView2Controller result);
    }

    [ComImport, Guid("b96d755e-0319-4e92-a296-23436f46a1fc"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2Environment
    {
        [PreserveSig] int CreateCoreWebView2Controller(IntPtr parentWindow, ICoreWebView2CreateCoreWebView2ControllerCompletedHandler handler);
        [PreserveSig] int CreateWebResourceResponse(IntPtr content, int statusCode, [MarshalAs(UnmanagedType.LPWStr)] string reasonPhrase, [MarshalAs(UnmanagedType.LPWStr)] string headers, out IntPtr response);
        [PreserveSig] int get_BrowserVersionString([MarshalAs(UnmanagedType.LPWStr)] out string versionInfo);
        [PreserveSig] int add_NewBrowserVersionAvailable(IntPtr handler, out long token);
        [PreserveSig] int remove_NewBrowserVersionAvailable(long token);
    }

    [ComImport, Guid("4d00c0d1-9434-4eb6-8078-8697a560334f"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2Controller
    {
        [PreserveSig] int get_IsVisible([MarshalAs(UnmanagedType.Bool)] out bool isVisible);
        [PreserveSig] int put_IsVisible([MarshalAs(UnmanagedType.Bool)] bool isVisible);
        [PreserveSig] int get_Bounds(out RECT bounds);
        [PreserveSig] int put_Bounds(RECT bounds);
        [PreserveSig] int get_ZoomFactor(out double zoomFactor);
        [PreserveSig] int put_ZoomFactor(double zoomFactor);
        [PreserveSig] int add_ZoomFactorChanged(IntPtr handler, out long token);
        [PreserveSig] int remove_ZoomFactorChanged(long token);
        [PreserveSig] int SetBoundsAndZoomFactor(RECT bounds, double zoomFactor);
        [PreserveSig] int MoveFocus(int reason);
        [PreserveSig] int add_MoveFocusRequested(IntPtr handler, out long token);
        [PreserveSig] int remove_MoveFocusRequested(long token);
        [PreserveSig] int add_GotFocus(IntPtr handler, out long token);
        [PreserveSig] int remove_GotFocus(long token);
        [PreserveSig] int add_LostFocus(IntPtr handler, out long token);
        [PreserveSig] int remove_LostFocus(long token);
        [PreserveSig] int add_AcceleratorKeyPressed(IntPtr handler, out long token);
        [PreserveSig] int remove_AcceleratorKeyPressed(long token);
        [PreserveSig] int get_ParentWindow(out IntPtr parentWindow);
        [PreserveSig] int put_ParentWindow(IntPtr parentWindow);
        [PreserveSig] int NotifyParentWindowPositionChanged();
        [PreserveSig] int Close();
        [PreserveSig] int get_CoreWebView2([MarshalAs(UnmanagedType.Interface)] out ICoreWebView2 coreWebView2);
    }

    [ComImport, Guid("c979903e-d4ca-4228-92eb-47ee3fa96eab"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2Controller2 : ICoreWebView2Controller
    {
        [PreserveSig] new int get_IsVisible([MarshalAs(UnmanagedType.Bool)] out bool isVisible);
        [PreserveSig] new int put_IsVisible([MarshalAs(UnmanagedType.Bool)] bool isVisible);
        [PreserveSig] new int get_Bounds(out RECT bounds);
        [PreserveSig] new int put_Bounds(RECT bounds);
        [PreserveSig] new int get_ZoomFactor(out double zoomFactor);
        [PreserveSig] new int put_ZoomFactor(double zoomFactor);
        [PreserveSig] new int add_ZoomFactorChanged(IntPtr handler, out long token);
        [PreserveSig] new int remove_ZoomFactorChanged(long token);
        [PreserveSig] new int SetBoundsAndZoomFactor(RECT bounds, double zoomFactor);
        [PreserveSig] new int MoveFocus(int reason);
        [PreserveSig] new int add_MoveFocusRequested(IntPtr handler, out long token);
        [PreserveSig] new int remove_MoveFocusRequested(long token);
        [PreserveSig] new int add_GotFocus(IntPtr handler, out long token);
        [PreserveSig] new int remove_GotFocus(long token);
        [PreserveSig] new int add_LostFocus(IntPtr handler, out long token);
        [PreserveSig] new int remove_LostFocus(long token);
        [PreserveSig] new int add_AcceleratorKeyPressed(IntPtr handler, out long token);
        [PreserveSig] new int remove_AcceleratorKeyPressed(long token);
        [PreserveSig] new int get_ParentWindow(out IntPtr parentWindow);
        [PreserveSig] new int put_ParentWindow(IntPtr parentWindow);
        [PreserveSig] new int NotifyParentWindowPositionChanged();
        [PreserveSig] new int Close();
        [PreserveSig] new int get_CoreWebView2([MarshalAs(UnmanagedType.Interface)] out ICoreWebView2 coreWebView2);
        [PreserveSig] int get_DefaultBackgroundColor(out COREWEBVIEW2_COLOR value);
        [PreserveSig] int put_DefaultBackgroundColor(COREWEBVIEW2_COLOR value);
    }

    [ComImport, Guid("e562e4f0-d7fa-43ac-8d71-c05150499f00"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2Settings
    {
        [PreserveSig] int get_IsScriptEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_IsScriptEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_IsWebMessageEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_IsWebMessageEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_AreDefaultScriptDialogsEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_AreDefaultScriptDialogsEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_IsStatusBarEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_IsStatusBarEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_AreDevToolsEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_AreDevToolsEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_AreDefaultContextMenusEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_AreDefaultContextMenusEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_AreHostObjectsAllowed([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_AreHostObjectsAllowed([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_IsZoomControlEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_IsZoomControlEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
        [PreserveSig] int get_IsBuiltInErrorPageEnabled([MarshalAs(UnmanagedType.Bool)] out bool value);
        [PreserveSig] int put_IsBuiltInErrorPageEnabled([MarshalAs(UnmanagedType.Bool)] bool value);
    }

    [ComImport, Guid("76eceacb-0462-4d94-ac83-423a6793775e"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2
    {
        [PreserveSig] int get_Settings([MarshalAs(UnmanagedType.Interface)] out ICoreWebView2Settings settings);
        [PreserveSig] int get_Source([MarshalAs(UnmanagedType.LPWStr)] out string uri);
        [PreserveSig] int Navigate([MarshalAs(UnmanagedType.LPWStr)] string uri);
        [PreserveSig] int NavigateToString([MarshalAs(UnmanagedType.LPWStr)] string htmlContent);
        [PreserveSig] int add_NavigationStarting(IntPtr h, out long t);
        [PreserveSig] int remove_NavigationStarting(long t);
        [PreserveSig] int add_ContentLoading(IntPtr h, out long t);
        [PreserveSig] int remove_ContentLoading(long t);
        [PreserveSig] int add_SourceChanged(IntPtr h, out long t);
        [PreserveSig] int remove_SourceChanged(long t);
        [PreserveSig] int add_HistoryChanged(IntPtr h, out long t);
        [PreserveSig] int remove_HistoryChanged(long t);
        [PreserveSig] int add_NavigationCompleted(IntPtr h, out long t);
        [PreserveSig] int remove_NavigationCompleted(long t);
        [PreserveSig] int add_FrameNavigationStarting(IntPtr h, out long t);
        [PreserveSig] int remove_FrameNavigationStarting(long t);
        [PreserveSig] int add_FrameNavigationCompleted(IntPtr h, out long t);
        [PreserveSig] int remove_FrameNavigationCompleted(long t);
        [PreserveSig] int add_ScriptDialogOpening(IntPtr h, out long t);
        [PreserveSig] int remove_ScriptDialogOpening(long t);
        [PreserveSig] int add_PermissionRequested(IntPtr h, out long t);
        [PreserveSig] int remove_PermissionRequested(long t);
        [PreserveSig] int add_ProcessFailed(IntPtr h, out long t);
        [PreserveSig] int remove_ProcessFailed(long t);
        [PreserveSig] int AddScriptToExecuteOnDocumentCreated([MarshalAs(UnmanagedType.LPWStr)] string js, IntPtr h);
        [PreserveSig] int RemoveScriptToExecuteOnDocumentCreated([MarshalAs(UnmanagedType.LPWStr)] string id);
        [PreserveSig] int ExecuteScript([MarshalAs(UnmanagedType.LPWStr)] string js, IntPtr h);
        [PreserveSig] int CapturePreview(int fmt, IntPtr stream, IntPtr h);
        [PreserveSig] int Reload();
        [PreserveSig] int PostWebMessageAsJson([MarshalAs(UnmanagedType.LPWStr)] string json);
        [PreserveSig] int PostWebMessageAsString([MarshalAs(UnmanagedType.LPWStr)] string str);
        [PreserveSig] int add_WebMessageReceived(ICoreWebView2WebMessageReceivedEventHandler h, out long t);
        [PreserveSig] int remove_WebMessageReceived(long t);
    }

    [ComImport, Guid("57213f19-00e6-49fa-8e07-898ea01ecbd2"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2WebMessageReceivedEventHandler
    {
        [PreserveSig] int Invoke(ICoreWebView2 sender, ICoreWebView2WebMessageReceivedEventArgs args);
    }

    [ComImport, Guid("0f99a40c-e962-4207-9e92-e3d542eff849"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface ICoreWebView2WebMessageReceivedEventArgs
    {
        [PreserveSig] int get_Source([MarshalAs(UnmanagedType.LPWStr)] out string value);
        [PreserveSig] int get_WebMessageAsJson([MarshalAs(UnmanagedType.LPWStr)] out string value);
        [PreserveSig] int TryGetWebMessageAsString([MarshalAs(UnmanagedType.LPWStr)] out string value);
    }

    [UnmanagedFunctionPointer(CallingConvention.StdCall, CharSet = CharSet.Unicode)]
    delegate int CreateEnvInternalDel(
        [MarshalAs(UnmanagedType.Bool)] bool checkEdge,
        int runtimeType,
        [MarshalAs(UnmanagedType.LPWStr)] string userDataFolder,
        IntPtr options,
        ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler handler);

    static class Native
    {
        public const int WM_APP_TOGGLE = 0x8000 + 100;
        public const int WM_NCLBUTTONDOWN = 0x00A1;
        public const int HTCAPTION = 2;
        [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
        public static extern IntPtr LoadLibrary(string lpFileName);
        [DllImport("kernel32.dll", CharSet = CharSet.Ansi, SetLastError = true)]
        public static extern IntPtr GetProcAddress(IntPtr hModule, string procName);
        [DllImport("user32.dll")]
        public static extern bool ReleaseCapture();
        [DllImport("user32.dll")]
        public static extern IntPtr SendMessage(IntPtr hWnd, int msg, IntPtr wParam, IntPtr lParam);
        [DllImport("user32.dll")]
        public static extern bool SetForegroundWindow(IntPtr hWnd);
        [DllImport("dwmapi.dll")]
        public static extern int DwmSetWindowAttribute(IntPtr hwnd, int attr, ref int attrValue, int attrSize);
    }

    sealed class EnvHandler : ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler
    {
        private readonly Action<int, ICoreWebView2Environment> _cb;
        public EnvHandler(Action<int, ICoreWebView2Environment> cb) { _cb = cb; }
        public int Invoke(int hr, ICoreWebView2Environment env) { _cb(hr, env); return 0; }
    }

    sealed class CtrlHandler : ICoreWebView2CreateCoreWebView2ControllerCompletedHandler
    {
        private readonly Action<int, ICoreWebView2Controller> _cb;
        public CtrlHandler(Action<int, ICoreWebView2Controller> cb) { _cb = cb; }
        public int Invoke(int hr, ICoreWebView2Controller ctrl) { _cb(hr, ctrl); return 0; }
    }

    sealed class MsgHandler : ICoreWebView2WebMessageReceivedEventHandler
    {
        private readonly Action<string> _cb;
        public MsgHandler(Action<string> cb) { _cb = cb; }
        public int Invoke(ICoreWebView2 sender, ICoreWebView2WebMessageReceivedEventArgs args)
        {
            string s;
            if (args.TryGetWebMessageAsString(out s) == 0 && !string.IsNullOrEmpty(s)) _cb(s);
            return 0;
        }
    }

    sealed class OverlayForm : Form
    {
        private readonly int _gamePid;
        private bool _isShown;
        private ICoreWebView2Environment _env;
        private ICoreWebView2Controller _ctrl;
        private ICoreWebView2 _wv;
        private EnvHandler _envHandler;
        private CtrlHandler _ctrlHandler;
        private MsgHandler _msgHandler;
        private System.Windows.Forms.Timer _pidTimer;

        public OverlayForm(int gamePid, bool startShown)
        {
            _gamePid = gamePid;
            _isShown = startShown;

            Text = "WickedTrainerOverlayWindow";
            FormBorderStyle = FormBorderStyle.None;
            StartPosition = FormStartPosition.Manual;
            TopMost = true;
            ShowInTaskbar = false;
            BackColor = Color.FromArgb(7, 11, 14);
            Opacity = startShown ? 0.985 : 0.0;

            var wa = Screen.PrimaryScreen.WorkingArea;
            int w = Math.Min(1280, Math.Max(980, wa.Width - 120));
            int h = Math.Min(820, Math.Max(640, wa.Height - 100));
            Bounds = new Rectangle(wa.Left + (wa.Width - w) / 2, wa.Top + (wa.Height - h) / 2, w, h);

            Load += (s, e) =>
            {
                try
                {
                    int pref = 2; // DWMWCP_ROUND
                    Native.DwmSetWindowAttribute(Handle, 33, ref pref, sizeof(int));
                }
                catch { }
                InitWebView2();
                if (!_isShown) HideOverlay(false);
                else NotifyOverlayState(true);
            };
            FormClosing += (s, e) => NotifyOverlayState(false);
            Resize += (s, e) => UpdateBounds();

            if (_gamePid > 0)
            {
                _pidTimer = new System.Windows.Forms.Timer { Interval = 1000 };
                _pidTimer.Tick += (s, e) =>
                {
                    try
                    {
                        var p = Process.GetProcessById(_gamePid);
                        if (p == null || p.HasExited) Application.Exit();
                    }
                    catch { Application.Exit(); }
                };
                _pidTimer.Start();
            }
        }

        protected override void WndProc(ref Message m)
        {
            if (m.Msg == Native.WM_APP_TOGGLE)
            {
                ToggleOverlay();
                return;
            }
            base.WndProc(ref m);
        }

        private void ToggleOverlay()
        {
            if (_isShown) HideOverlay(true);
            else ShowOverlay();
        }

        private static void NotifyOverlayState(bool visible)
        {
            ThreadPool.QueueUserWorkItem(_ =>
            {
                try
                {
                    var req = (HttpWebRequest)WebRequest.Create("http://127.0.0.1:19835/api/overlay-state");
                    req.Method = "POST";
                    req.ContentType = "application/json";
                    req.Headers["X-Wicked-Overlay"] = "1";
                    req.Timeout = 400;
                    byte[] body = Encoding.UTF8.GetBytes(visible ? "{\"visible\":true}" : "{\"visible\":false}");
                    req.ContentLength = body.Length;
                    using (var st = req.GetRequestStream()) st.Write(body, 0, body.Length);
                    using (var resp = req.GetResponse()) { }
                }
                catch { }
            });
        }

        private void ShowOverlay()
        {
            _isShown = true;
            NotifyOverlayState(true);
            Opacity = 0.985;
            Show();
            if (_ctrl != null) _ctrl.put_IsVisible(true);
            TopMost = true;
            BringToFront();
            Activate();
            Native.SetForegroundWindow(Handle);
            if (_ctrl != null) _ctrl.MoveFocus(0);
            if (_wv != null) _wv.ExecuteScript("window.__onOverlayShown && window.__onOverlayShown();", IntPtr.Zero);
        }

        private void HideOverlay(bool refocusGame)
        {
            _isShown = false;
            if (_ctrl != null) _ctrl.put_IsVisible(false);
            Hide();
            NotifyOverlayState(false);
            if (refocusGame && _gamePid > 0)
            {
                try
                {
                    var p = Process.GetProcessById(_gamePid);
                    if (p != null && p.MainWindowHandle != IntPtr.Zero)
                        Native.SetForegroundWindow(p.MainWindowHandle);
                }
                catch { }
            }
        }

        private new void UpdateBounds()
        {
            if (_ctrl == null) return;
            _ctrl.put_Bounds(new RECT { Left = 0, Top = 0, Right = ClientSize.Width, Bottom = ClientSize.Height });
        }

        private bool _fallbackShown;

        private void ShowFallbackUI()
        {
            if (_fallbackShown) return;
            _fallbackShown = true;
            KeyPreview = true;
            KeyDown += (s, e) => { if (e.KeyCode == Keys.Escape) HideOverlay(true); };

            var panel = new Panel { Dock = DockStyle.Fill, BackColor = Color.FromArgb(14, 18, 24), Padding = new Padding(40) };
            var title = new Label
            {
                Text = "《恶意不息》内置修改器 — 未检测到 Edge WebView2",
                ForeColor = Color.FromArgb(240, 210, 140),
                Font = new Font("Microsoft YaHei UI", 16f, FontStyle.Bold),
                AutoSize = true,
                Location = new Point(40, 48)
            };
            var desc = new Label
            {
                Text = "修改器核心服务已在本地运行，你可以直接用电脑默认浏览器打开控制面板：\r\nhttp://127.0.0.1:19835\r\n\r\n若想在游戏内悬浮显示，请安装微软 Edge WebView2 运行时（Windows 10/11 通常自带）。",
                ForeColor = Color.FromArgb(215, 222, 232),
                Font = new Font("Microsoft YaHei UI", 11f),
                AutoSize = true,
                Location = new Point(40, 102)
            };
            var btnOpen = new Button
            {
                Text = "在浏览器中打开修改器面板",
                BackColor = Color.FromArgb(186, 134, 62),
                ForeColor = Color.White,
                FlatStyle = FlatStyle.Flat,
                Font = new Font("Microsoft YaHei UI", 10.5f, FontStyle.Bold),
                Size = new Size(230, 42),
                Location = new Point(40, 210)
            };
            btnOpen.FlatAppearance.BorderSize = 0;
            btnOpen.Click += (s, e) =>
            {
                try { Process.Start("http://127.0.0.1:19835/"); } catch { }
                HideOverlay(false);
            };
            var btnClose = new Button
            {
                Text = "关闭窗口 (Esc)",
                BackColor = Color.FromArgb(42, 48, 60),
                ForeColor = Color.FromArgb(220, 225, 235),
                FlatStyle = FlatStyle.Flat,
                Font = new Font("Microsoft YaHei UI", 10.5f),
                Size = new Size(140, 42),
                Location = new Point(288, 210)
            };
            btnClose.FlatAppearance.BorderSize = 0;
            btnClose.Click += (s, e) => HideOverlay(true);

            panel.Controls.Add(title);
            panel.Controls.Add(desc);
            panel.Controls.Add(btnOpen);
            panel.Controls.Add(btnClose);
            Controls.Add(panel);
        }

        private void InitWebView2()
        {
            int rt;
            string dll = FindEmbeddedWebViewDll(out rt);
            if (string.IsNullOrEmpty(dll)) { ShowFallbackUI(); return; }
            IntPtr mod = Native.LoadLibrary(dll);
            if (mod == IntPtr.Zero) { ShowFallbackUI(); return; }
            IntPtr fnPtr = Native.GetProcAddress(mod, "CreateWebViewEnvironmentWithOptionsInternal");
            if (fnPtr == IntPtr.Zero) { ShowFallbackUI(); return; }

            string udf = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "WickedTrainerOverlay_WV2");
            try { Directory.CreateDirectory(udf); } catch { }

            _envHandler = new EnvHandler((hr, env) =>
            {
                if (hr != 0 || env == null) { BeginInvoke((Action)ShowFallbackUI); return; }
                _env = env;
                _ctrlHandler = new CtrlHandler((hr2, ctrl) =>
                {
                    if (hr2 != 0 || ctrl == null) { BeginInvoke((Action)ShowFallbackUI); return; }
                    _ctrl = ctrl;
                    var ctrl2 = ctrl as ICoreWebView2Controller2;
                    if (ctrl2 != null) ctrl2.put_DefaultBackgroundColor(new COREWEBVIEW2_COLOR { A = 255, R = 7, G = 11, B = 14 });
                    UpdateBounds();
                    ctrl.put_IsVisible(_isShown);
                    ctrl.get_CoreWebView2(out _wv);
                    if (_wv != null)
                    {
                        ICoreWebView2Settings st;
                        if (_wv.get_Settings(out st) == 0 && st != null)
                        {
                            st.put_IsStatusBarEnabled(false);
                            st.put_AreDefaultContextMenusEnabled(false);
                            st.put_AreDevToolsEnabled(true);
                        }
                        _msgHandler = new MsgHandler(msg =>
                        {
                            if (msg == "hide") BeginInvoke((Action)(() => HideOverlay(true)));
                            else if (msg == "drag") BeginInvoke((Action)(() =>
                            {
                                Native.ReleaseCapture();
                                Native.SendMessage(Handle, Native.WM_NCLBUTTONDOWN, (IntPtr)Native.HTCAPTION, IntPtr.Zero);
                            }));
                        });
                        long tok;
                        _wv.add_WebMessageReceived(_msgHandler, out tok);
                        _wv.Navigate("http://127.0.0.1:19835/");
                    }
                });
                _env.CreateCoreWebView2Controller(Handle, _ctrlHandler);
            });

            var create = (CreateEnvInternalDel)Marshal.GetDelegateForFunctionPointer(fnPtr, typeof(CreateEnvInternalDel));
            create(false, rt, udf, IntPtr.Zero, _envHandler);
        }

        private static string FindEmbeddedWebViewDll(out int runtimeType)
        {
            runtimeType = 0;
            string[] wv2Roots = {
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86), @"Microsoft\EdgeWebView\Application"),
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFiles), @"Microsoft\EdgeWebView\Application"),
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), @"Microsoft\EdgeWebView\Application")
            };
            string found = ScanLatest(wv2Roots);
            if (!string.IsNullOrEmpty(found)) { runtimeType = 0; return found; }
            string[] edgeRoots = {
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86), @"Microsoft\Edge\Application"),
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFiles), @"Microsoft\Edge\Application")
            };
            found = ScanLatest(edgeRoots);
            if (!string.IsNullOrEmpty(found)) { runtimeType = 1; return found; }
            return null;
        }

        private static string ScanLatest(string[] roots)
        {
            Version bestV = null;
            string bestP = null;
            foreach (var r in roots)
            {
                if (!Directory.Exists(r)) continue;
                try
                {
                    foreach (var d in Directory.GetDirectories(r))
                    {
                        string cand = Path.Combine(d, @"EBWebView\x64\EmbeddedBrowserWebView.dll");
                        if (!File.Exists(cand)) continue;
                        Version v;
                        if (!Version.TryParse(Path.GetFileName(d), out v)) v = new Version(0, 0, 0, 0);
                        if (bestV == null || v > bestV) { bestV = v; bestP = cand; }
                    }
                }
                catch { }
            }
            return bestP;
        }
    }

    static class Program
    {
        [STAThread]
        static void Main(string[] args)
        {
            int pid = 0;
            bool show = false;
            for (int i = 0; i < args.Length; i++)
            {
                if (args[i] == "--pid" && i + 1 < args.Length) int.TryParse(args[++i], out pid);
                else if (args[i] == "--show") show = true;
            }
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new OverlayForm(pid, show));
        }
    }
}
