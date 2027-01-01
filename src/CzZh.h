#ifndef CZ_UI_ZH_H
#define CZ_UI_ZH_H

#include <cstdlib>
#include <string>
#include <string_view>
#include <unordered_map>

// Cuarzo UI 显示层中文映射（仅翻译绘制到屏幕的菜单/标签文字，不碰内部命令 ID、快捷键和回调）
// 规则：
//  - 语言环境为中文（LC_ALL/LC_MESSAGES/LC_TIME/LANG 以 zh 开头，或 CUARZO_LANG=zh）时返回简体中文；
//  - 其他语言环境 100% 原样返回原文字符串（英文/西文原版完整保留）；
//  - 手动覆盖：CUARZO_LANG=en 强制英文，CUARZO_LANG=zh 强制中文。
namespace cz_ui_i18n
{
    inline bool IsChinese() noexcept
    {
        static const bool zh = []() noexcept {
            if (const char *force = std::getenv("CUARZO_LANG"); force && force[0])
                return std::string_view(force).starts_with("zh");
            for (const char *var : { "LC_ALL", "LC_MESSAGES", "LC_TIME", "LANG" })
            {
                if (const char *v = std::getenv(var); v && v[0])
                {
                    std::string_view sv(v);
                    if (sv == "C" || sv == "POSIX") continue;
                    return sv.starts_with("zh");
                }
            }
            return false;
        }();
        return zh;
    }

    inline std::string Translate(const std::string &text)
    {
        if (!IsChinese() || text.empty())
            return text;

        static const std::unordered_map<std::string, std::string> table = {
            // ---- 顶栏与苹果菜单（SystemMenu / AppMenu） ----
            {"High Performance", "高性能"},
            {"Dark Mode", "深色模式"},
            {"Night Shift", "夜览"},
            {"Keyboard Light", "键盘背光"},
            {"Bluetooth", "蓝牙"},
            {"Looking for networks…", "正在查找网络…"},
            {"If an app doesn’t respond for a while, select its name and click Force Quit.", "如果某个应用长时间无响应，请选中它的名称并点击“强制退出”。"},
            {"Force Quit Applications", "强制退出应用程序"},
            {"No Inputs", "无输入设备"},
            {"No Outputs", "无输出设备"},
            {"Version", "版本"},
            {"Desk", "访达"},
            {"About This Computer", "关于本机"},
            {"System Settings…", "系统设置…"},
            {"System Settings", "系统设置"},
            {"App Store…", "App Store…"},
            {"Force Quit…", "强制退出…"},
            {"Force Quit", "强制退出"},
            {"Sleep", "睡眠"},
            {"Restart…", "重新启动…"},
            {"Restart", "重新启动"},
            {"Shut Down…", "关机…"},
            {"Shut Down", "关机"},
            {"Lock Screen", "锁定屏幕"},
            {"Log Out…", "退出登录…"},
            {"Log Out", "退出登录"},
            {"Are you sure you want to restart your computer now?", "确定要现在重新启动电脑吗？"},
            {"Are you sure you want to shut down your computer now?", "确定要现在关闭电脑吗？"},
            {"Are you sure you want to log out?", "确定要退出登录吗？"},
            {"Apps that are open will be closed.", "当前打开的应用将会被关闭。"},
            {"Cancel", "取消"},
            {"OK", "好"},
            {"Yes", "是"},
            {"No", "否"},
            {"About", "关于"},
            {"Settings…", "设置…"},
            {"Preferences…", "偏好设置…"},
            {"Services", "服务"},
            {"No Services Apply", "没有可用的服务"},
            {"Hide", "隐藏"},
            {"Hide Others", "隐藏其他"},
            {"Show All", "全部显示"},
            {"Quit", "退出"},
            {"The open apps can’t be listed.", "无法列出当前打开的应用。"},
            {"You can open this window by pressing Super+Alt+Escape.", "你可以按 Super+Alt+Esc 打开此窗口。"},
            {"Unavailable", "不可用"},
            {"(Not Responding)", "（未响应）"},
            {"Stop", "停止"},
            {"Start Recording", "开始录制"},
            {"Stop Recording", "停止录制"},
            {"Advanced Settings…", "高级设置…"},
            {"Incorrect password for \"", "密码不正确：\""},

            // ---- 菜单栏大类（File/Edit/View/Go/Window/Help） ----
            {"File", "文件"},
            {"Edit", "编辑"},
            {"View", "显示"},
            {"Go", "前往"},
            {"Window", "窗口"},
            {"Help", "帮助"},

            // ---- 西语兜底菜单（真机这一版 DeskMenus 内建） ----
            {"Archivo", "文件"},
            {"Nuevo", "新建"},
            {"Abrir…", "打开…"},
            {"Abrir Reciente", "最近使用的项目"},
            {"Vaciar Menú", "清除菜单"},
            {"Guardar", "存储"},
            {"Cerrar", "关闭"},
            {"Edición", "编辑"},
            {"Deshacer", "撤销"},
            {"Rehacer", "重做"},
            {"Cortar", "剪切"},
            {"Copiar", "拷贝"},
            {"Pegar", "粘贴"},
            {"Visualización", "显示"},
            {"Mostrar Barra Lateral", "显示边栏"},
            {"Mostrar Barra de Estado", "显示状态栏"},
            {"Pantalla Completa", "进入全屏幕"},
            {"Ir", "前往"},
            {"Atrás", "返回"},
            {"Adelante", "前进"},
            {"Ventana", "窗口"},
            {"Minimizar", "最小化"},
            {"Ayuda", "帮助"},
            {"Ayuda de Desk", "访达帮助"},

            // ---- 文件/编辑/显示/前往/窗口 菜单项与右键菜单 ----
            {"New", "新建"},
            {"New Window", "新建窗口"},
            {"New Folder", "新建文件夹"},
            {"Open", "打开"},
            {"Open…", "打开…"},
            {"Open in New Window", "在新窗口中打开"},
            {"Open Recent", "最近使用的项目"},
            {"Open With", "打开方式"},
            {"Clear Menu", "清除菜单"},
            {"Save", "存储"},
            {"Save As…", "存储为…"},
            {"Close", "关闭"},
            {"Close Window", "关闭窗口"},
            {"Close All", "全部关闭"},
            {"Get Info", "显示简介"},
            {"Undo", "撤销"},
            {"Redo", "重做"},
            {"Cut", "剪切"},
            {"Copy", "拷贝"},
            {"Duplicate", "复制"},
            {"Paste", "粘贴"},
            {"Select All", "全选"},
            {"Rename", "重命名"},
            {"Move to Trash", "移到废纸篓"},
            {"Empty Trash", "清倒废纸篓"},
            {"Trash", "废纸篓"},
            {"Put Back", "放回原处"},
            {"Delete", "删除"},
            {"Keep Both", "保留两者"},
            {"Replace", "替换"},
            {"Merge", "合并"},
            {"Skip", "跳过"},
            {"Move", "移动"},
            {"Eject", "推出"},

            // ---- 压缩/解压 ----
            {"Expand", "解压"},
            {"Compress", "压缩"},
            {"Compress As…", "压缩为…"},

            // ---- 桌面右键与视图 ----
            {"Clean Up", "整理"},
            {"Clean Up By", "整理方式"},
            {"Sort By", "排序方式"},
            {"Sort by Name", "按名称排序"},
            {"Sort by Kind", "按种类排序"},
            {"Sort by Size", "按大小排序"},
            {"Sort by Date", "按日期排序"},
            {"Custom Order", "自定义顺序"},
            {"Name", "名称"},
            {"Kind", "种类"},
            {"Size", "大小"},
            {"Date Modified", "修改日期"},
            {"Date Created", "创建日期"},
            {"Custom", "自定义"},
            {"Larger Icons", "放大图标"},
            {"Smaller Icons", "缩小图标"},
            {"Show View Options", "显示视图选项"},
            {"View Options", "视图选项"},
            {"Show Desktop Picture", "显示桌面图片"},
            {"Set Desktop Picture", "设为桌面背景"},
            {"Show Hidden Files", "显示隐藏文件"},
            {"Show Sidebar", "显示边栏"},
            {"Hide Sidebar", "隐藏边栏"},
            {"Show Status Bar", "显示状态栏"},
            {"Show Path Bar", "显示路径栏"},
            {"Show Tabs", "显示标签页"},
            {"Enter Full Screen", "进入全屏幕"},
            {"Exit Full Screen", "退出全屏幕"},
            {"Fill Screen", "填充屏幕"},
            {"Fit to Screen", "适合屏幕"},
            {"Stretch to Fill Screen", "拉伸填充屏幕"},
            {"Right Size This Column", "调整此列宽度"},
            {"Right Size All Columns Equally", "等宽调整所有列"},
            {"Right Size All Columns Individually", "单独调整所有列宽度"},
            {"Open Desktop Folder", "打开桌面文件夹"},
            {"Launch Terminal from Here", "在此处打开终端"},

            // ---- 前往菜单与导航 ----
            {"Back", "返回"},
            {"Forward", "前进"},
            {"Enclosing Folder", "上级文件夹"},
            {"Documents", "文稿"},
            {"Desktop", "桌面"},
            {"Downloads", "下载"},
            {"Home", "主目录"},
            {"Computer", "电脑"},
            {"Pictures", "图片"},
            {"Music", "音乐"},
            {"Videos", "视频"},
            {"Movies", "影片"},
            {"AirDrop", "隔空投送"},
            {"Recents", "最近使用"},

            // ---- 窗口菜单 ----
            {"Minimize", "最小化"},
            {"Zoom", "缩放"},
            {"Toggle Fullscreen", "切换全屏"},
            {"Toggle Maximized", "切换最大化"},
            {"Toggle Minimized", "切换最小化"},
            {"Bring All to Front", "前置全部窗口"},

            // ---- Dock（Shelf）菜单 ----
            {"Options", "选项"},
            {"Keep in Dock", "保留在程序坞中"},
            {"Remove from Dock", "从程序坞中移除"},
            {"Remove from Sidebar", "从边栏移除"},
            {"Turn Hiding On", "开启自动隐藏"},
            {"Turn Hiding Off", "关闭自动隐藏"},
            {"Relaunch", "重新打开"},
            {"Restore", "恢复"},
            {"Open Launchpad", "打开启动台"},
            {"Edit App…", "编辑应用…"},
            {"Open With…", "打开方式…"},
            {"Pin to Dock", "固定到程序坞"},

            // ---- 通用状态/控件词 ----
            {"On", "开"},
            {"Off", "关"},
            {"Done", "完成"},
            {"Apply", "应用"},
            {"Search", "搜索"},
            {"More…", "更多…"},
            {"Waiting…", "等待中…"},
            {"Waiting for the password…", "正在等待输入密码…"},
            {"Cancelling…", "正在取消…"},
            {"Finishing…", "正在完成…"},
            {"Capacity:", "容量："},
            {"Format:", "格式："},
            {"Size:", "大小："},
            {"Modified:", "修改日期："},
            {"Everyone", "所有人"},
        };

        if (const auto it = table.find(text); it != table.end())
            return it->second;

        // 动态前后缀模板（保持用户应用名/文件名原样，只翻译外层菜单句式）
        if (text.starts_with("Open With ") && text.size() > 10)
            return "打开方式：" + text.substr(10);
        if (text.starts_with("Open Using ") && text.size() > 11)
            return "打开方式：" + text.substr(11);
        if (text.starts_with("Eject “") && text.ends_with("”"))
            return "推出“" + text.substr(8);
        if (text.starts_with("Compress “") && text.ends_with("”"))
            return "压缩“" + text.substr(11);
        if (text.starts_with("Open “") && text.ends_with("”"))
            return "打开“" + text.substr(7);
        if (text.starts_with("Log Out “") && text.ends_with("”…"))
            return "退出登录 “" + text.substr(10);
        if (text.starts_with("Compress ") && text.ends_with(" Items"))
        {
            std::string mid = text.substr(9, text.size() - 9 - 6);
            return "压缩 " + mid + " 个项目";
        }
        return text;
    }
}

inline std::string CzZh(const std::string &s) { return cz_ui_i18n::Translate(s); }

#endif // CZ_UI_ZH_H
