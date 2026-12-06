#include <webkit2/webkit2.h>
#include <gtk/gtk.h>
#include <cstdio>
#include <glib/gstdio.h>
#include <cstring>
#include <cctype>
#include <string>
#include <sys/stat.h>
#include <ctime>
#include <vector>
#include <memory>
#include <algorithm>
#include <sstream>
#include <cmath>
#include <cstdlib>
#include <pango/pango.h>

enum IconType {
    ICON_BACK = 0,
    ICON_FORWARD,
    ICON_REFRESH,
    ICON_STAR_OUTLINE,
    ICON_STAR_FILLED,
    ICON_BOOKMARKS,
    ICON_DOWNLOAD,
    ICON_PLUS,
    ICON_CLOSE,
    ICON_SETTINGS,
    ICON_HISTORY,
    ICON_GLOBE,
    ICON_APP_LOGO,
    ICON_COPY,
    ICON_WEBKIT_LOGO
};

static gboolean on_vector_icon_draw(GtkWidget* widget, cairo_t* cr, gpointer) {
    int icon_val = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(widget), "wb_icon_type"));
    IconType type = static_cast<IconType>(icon_val);
    const int w = gtk_widget_get_allocated_width(widget);
    const int h = gtk_widget_get_allocated_height(widget);
    const double s = std::min(w, h);
    const double cx = w * 0.5;
    const double cy = h * 0.5;

    GtkStyleContext* ctx = gtk_widget_get_style_context(widget);
    GdkRGBA fg;
    GtkStateFlags flags = gtk_widget_get_state_flags(widget);
    gtk_style_context_get_color(ctx, flags, &fg);
    if (!gtk_widget_is_sensitive(widget) || (flags & GTK_STATE_FLAG_INSENSITIVE)) {
        fg.alpha *= 0.28;
    }

    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_ROUND);
    cairo_set_source_rgba(cr, fg.red, fg.green, fg.blue, fg.alpha);

    switch (type) {
        case ICON_BACK: {
            cairo_set_line_width(cr, 1.8);
            double d = s * 0.28;
            cairo_move_to(cr, cx + d, cy);
            cairo_line_to(cr, cx - d, cy);
            cairo_move_to(cr, cx - d * 0.15, cy - d * 0.85);
            cairo_line_to(cr, cx - d, cy);
            cairo_line_to(cr, cx - d * 0.15, cy + d * 0.85);
            cairo_stroke(cr);
            break;
        }
        case ICON_FORWARD: {
            cairo_set_line_width(cr, 1.8);
            double d = s * 0.28;
            cairo_move_to(cr, cx - d, cy);
            cairo_line_to(cr, cx + d, cy);
            cairo_move_to(cr, cx + d * 0.15, cy - d * 0.85);
            cairo_line_to(cr, cx + d, cy);
            cairo_line_to(cr, cx + d * 0.15, cy + d * 0.85);
            cairo_stroke(cr);
            break;
        }
        case ICON_REFRESH: {
            cairo_set_line_width(cr, 1.8);
            double r = s * 0.30;
            cairo_arc(cr, cx, cy, r, -0.35, 1.45 * M_PI);
            cairo_stroke(cr);
            double ax = cx + r * std::cos(-0.35);
            double ay = cy + r * std::sin(-0.35);
            cairo_move_to(cr, ax - r * 0.45, ay - r * 0.15);
            cairo_line_to(cr, ax + r * 0.05, ay + r * 0.1);
            cairo_line_to(cr, ax + r * 0.15, ay - r * 0.45);
            cairo_stroke(cr);
            break;
        }
        case ICON_CLOSE: {
            cairo_set_line_width(cr, 1.5);
            double d = s * 0.24;
            cairo_move_to(cr, cx - d, cy - d);
            cairo_line_to(cr, cx + d, cy + d);
            cairo_move_to(cr, cx + d, cy - d);
            cairo_line_to(cr, cx - d, cy + d);
            cairo_stroke(cr);
            break;
        }
        case ICON_STAR_OUTLINE:
        case ICON_STAR_FILLED: {
            double outer = s * 0.36;
            double inner = s * 0.16;
            for (int i = 0; i < 10; ++i) {
                double ang = -M_PI / 2.0 + i * (M_PI / 5.0);
                double rad = (i % 2 == 0) ? outer : inner;
                double px = cx + rad * std::cos(ang);
                double py = cy + rad * std::sin(ang);
                if (i == 0) cairo_move_to(cr, px, py);
                else cairo_line_to(cr, px, py);
            }
            cairo_close_path(cr);
            if (type == ICON_STAR_FILLED) {
                cairo_set_source_rgba(cr, 0.0, 0.38, 0.87, 1.0);
                cairo_fill_preserve(cr);
            }
            cairo_set_line_width(cr, 1.6);
            cairo_stroke(cr);
            break;
        }
        case ICON_BOOKMARKS: {
            cairo_set_line_width(cr, 1.7);
            double bw = s * 0.24;
            double bh = s * 0.34;
            cairo_move_to(cr, cx - bw, cy - bh);
            cairo_line_to(cr, cx + bw, cy - bh);
            cairo_line_to(cr, cx + bw, cy + bh);
            cairo_line_to(cr, cx, cy + bh * 0.42);
            cairo_line_to(cr, cx - bw, cy + bh);
            cairo_close_path(cr);
            cairo_stroke(cr);
            break;
        }
        case ICON_DOWNLOAD: {
            cairo_set_line_width(cr, 1.8);
            double d = s * 0.26;
            cairo_move_to(cr, cx, cy - d);
            cairo_line_to(cr, cx, cy + d * 0.45);
            cairo_move_to(cr, cx - d * 0.65, cy - d * 0.05);
            cairo_line_to(cr, cx, cy + d * 0.55);
            cairo_line_to(cr, cx + d * 0.65, cy - d * 0.05);
            cairo_move_to(cr, cx - d, cy + d * 0.85);
            cairo_line_to(cr, cx + d, cy + d * 0.85);
            cairo_stroke(cr);
            break;
        }
        case ICON_PLUS: {
            cairo_set_line_width(cr, 1.7);
            double d = s * 0.26;
            cairo_move_to(cr, cx - d, cy); cairo_line_to(cr, cx + d, cy);
            cairo_move_to(cr, cx, cy - d); cairo_line_to(cr, cx, cy + d);
            cairo_stroke(cr);
            break;
        }
        case ICON_SETTINGS: {
            cairo_set_line_width(cr, 1.5);
            double r_out = s * 0.30;
            double r_in = s * 0.14;
            cairo_arc(cr, cx, cy, r_in, 0, 2 * M_PI);
            cairo_stroke(cr);
            cairo_arc(cr, cx, cy, r_out * 0.78, 0, 2 * M_PI);
            cairo_stroke(cr);
            for (int i = 0; i < 6; ++i) {
                double a = i * (M_PI / 3.0);
                cairo_move_to(cr, cx + r_out * 0.72 * std::cos(a), cy + r_out * 0.72 * std::sin(a));
                cairo_line_to(cr, cx + r_out * 1.05 * std::cos(a), cy + r_out * 1.05 * std::sin(a));
            }
            cairo_stroke(cr);
            break;
        }
        case ICON_HISTORY: {
            cairo_set_line_width(cr, 1.5);
            double r = s * 0.36;
            cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
            cairo_stroke(cr);
            cairo_move_to(cr, cx, cy - r * 0.52);
            cairo_line_to(cr, cx, cy);
            cairo_line_to(cr, cx + r * 0.44, cy + r * 0.24);
            cairo_stroke(cr);
            break;
        }
        case ICON_GLOBE: {
            cairo_set_line_width(cr, 1.4);
            double r = s * 0.36;
            cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
            cairo_stroke(cr);
            cairo_move_to(cr, cx - r, cy);
            cairo_line_to(cr, cx + r, cy);
            cairo_stroke(cr);
            cairo_save(cr);
            cairo_translate(cr, cx, cy);
            cairo_scale(cr, 0.48, 1.0);
            cairo_arc(cr, 0, 0, r, 0, 2 * M_PI);
            cairo_stroke(cr);
            cairo_restore(cr);
            break;
        }
        case ICON_APP_LOGO: {
            double r = s * 0.42;
            cairo_pattern_t* pat = cairo_pattern_create_linear(cx - r, cy - r, cx + r, cy + r);
            cairo_pattern_add_color_stop_rgb(pat, 0.0, 0.0, 0.38, 0.87);
            cairo_pattern_add_color_stop_rgb(pat, 1.0, 0.0, 0.75, 0.95);
            cairo_set_source(cr, pat);
            cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
            cairo_fill(cr);
            cairo_pattern_destroy(pat);

            cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.92);
            cairo_set_line_width(cr, 2.2);
            cairo_arc(cr, cx, cy, r * 0.62, 0, 2 * M_PI);
            cairo_stroke(cr);
            cairo_move_to(cr, cx - r * 0.62, cy);
            cairo_line_to(cr, cx + r * 0.62, cy);
            cairo_stroke(cr);
            cairo_save(cr);
            cairo_translate(cr, cx, cy);
            cairo_scale(cr, 0.48, 1.0);
            cairo_arc(cr, 0, 0, r * 0.62, 0, 2 * M_PI);
            cairo_stroke(cr);
            cairo_restore(cr);
            break;
        }
        case ICON_COPY: {
            cairo_set_line_width(cr, 1.5);
            double d = s * 0.24;
            cairo_rectangle(cr, cx - d * 0.45, cy - d * 0.45, d * 1.45, d * 1.55);
            cairo_stroke(cr);
            cairo_move_to(cr, cx - d * 0.45, cy - d * 0.90);
            cairo_line_to(cr, cx + d * 0.55, cy - d * 0.90);
            cairo_move_to(cr, cx - d * 0.95, cy - d * 0.90);
            cairo_line_to(cr, cx - d * 0.95, cy + d * 0.65);
            cairo_line_to(cr, cx - d * 0.45, cy + d * 0.65);
            cairo_stroke(cr);
            break;
        }
        case ICON_WEBKIT_LOGO: {
            double r = s * 0.42;
            cairo_pattern_t* pat = cairo_pattern_create_linear(cx - r, cy - r, cx + r, cy + r);
            cairo_pattern_add_color_stop_rgb(pat, 0.0, 0.12, 0.56, 0.96);
            cairo_pattern_add_color_stop_rgb(pat, 1.0, 0.05, 0.30, 0.72);
            cairo_set_source(cr, pat);
            cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
            cairo_fill(cr);
            cairo_pattern_destroy(pat);

            cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.95);
            cairo_set_line_width(cr, 1.8);
            cairo_arc(cr, cx, cy, r * 0.68, 0, 2 * M_PI);
            cairo_stroke(cr);
            cairo_move_to(cr, cx, cy);
            cairo_line_to(cr, cx + r * 0.42, cy - r * 0.42);
            cairo_move_to(cr, cx, cy);
            cairo_line_to(cr, cx - r * 0.42, cy + r * 0.42);
            cairo_stroke(cr);
            break;
        }
    }
    return FALSE;
}

static GtkWidget* create_vector_icon(IconType type, int size_px) {
    GtkWidget* da = gtk_drawing_area_new();
    gtk_widget_set_size_request(da, size_px, size_px);
    g_object_set_data(G_OBJECT(da), "wb_icon_type", GINT_TO_POINTER(static_cast<int>(type)));
    g_signal_connect(da, "draw", G_CALLBACK(on_vector_icon_draw), NULL);
    return da;
}

static void set_vector_icon_type(GtkWidget* da, IconType type) {
    if (!da || !GTK_IS_DRAWING_AREA(da)) return;
    g_object_set_data(G_OBJECT(da), "wb_icon_type", GINT_TO_POINTER(static_cast<int>(type)));
    gtk_widget_queue_draw(da);
}

static gboolean on_favicon_icon_draw(GtkWidget* widget, cairo_t* cr, gpointer) {
    cairo_surface_t* surf = static_cast<cairo_surface_t*>(g_object_get_data(G_OBJECT(widget), "wb_favicon"));
    if (!surf) return FALSE;
    const int sw = cairo_image_surface_get_width(surf);
    const int sh = cairo_image_surface_get_height(surf);
    const int w = gtk_widget_get_allocated_width(widget);
    const int h = gtk_widget_get_allocated_height(widget);
    if (sw > 0 && sh > 0 && w > 0 && h > 0) {
        const double scale = std::min((double)w / (double)sw, (double)h / (double)sh);
        const double ox = (w - sw * scale) * 0.5;
        const double oy = (h - sh * scale) * 0.5;
        cairo_save(cr);
        cairo_translate(cr, ox, oy);
        cairo_scale(cr, scale, scale);
        cairo_set_source_surface(cr, surf, 0, 0);
        cairo_pattern_set_filter(cairo_get_source(cr), CAIRO_FILTER_BILINEAR);
        cairo_paint(cr);
        cairo_restore(cr);
    }
    return FALSE;
}

static GtkWidget* create_favicon_widget(cairo_surface_t* surf, int size_px) {
    GtkWidget* da = gtk_drawing_area_new();
    gtk_widget_set_size_request(da, size_px, size_px);
    gtk_widget_set_halign(da, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(da, GTK_ALIGN_CENTER);
    gtk_widget_set_hexpand(da, FALSE);
    gtk_widget_set_vexpand(da, FALSE);
    cairo_surface_reference(surf);
    g_object_set_data_full(G_OBJECT(da), "wb_favicon", surf, (GDestroyNotify)cairo_surface_destroy);
    g_signal_connect(da, "draw", G_CALLBACK(on_favicon_icon_draw), NULL);
    return da;
}

static void run_selection_toolbar_script(WebKitWebView* view);
static void context_menu_run_js_finished(GObject* object, GAsyncResult* result, gpointer);
void open_preferences_tab(const char* section_name);
void sync_tab_bar(int explicit_current = -1);
void update_navigation_state(GtkWidget* explicit_page = nullptr);
void add_home_tab();
void refresh_home_page_ui(GtkWidget* home_page);
void refresh_all_home_tabs();

static GtkWidget* notebook = nullptr;
static GtkWidget* tab_bar_box = nullptr;
static GtkWidget* url_entry = nullptr;
static GtkWidget* progress_bar = nullptr;
static GtkWidget* tab_strip_scroll = nullptr;
static GtkWidget* nav_toolbar = nullptr;
static GtkWidget* perm_overlay_card = nullptr;
static GtkWidget* perm_overlay_title = nullptr;
static GtkWidget* perm_overlay_msg = nullptr;
static GtkWidget* perm_overlay_remember = nullptr;
static GtkWidget* status_overlay = nullptr;
static guint status_hide_timer = 0;
static guint resize_timer_id = 0;
static gboolean is_typing = FALSE;

static WebKitWebContext* web_context = nullptr;
static WebKitCookieManager* cookie_manager = nullptr;
static WebKitWebsiteDataManager* data_manager = nullptr;
static WebKitUserContentManager* user_content_manager = nullptr;
static WebKitUserContentFilterStore* content_filter_store = nullptr;

// 独立数据目录
static std::string base_dir = "/data/data/com.termux/files/home/.config/WebBrowser/data";
static std::string history_file = base_dir + "/history/history.txt";
static std::string bookmark_file = base_dir + "/bookmarks/bookmarks.txt";
static std::string adblock_file = base_dir + "/adblock/rules.txt";
static std::string permissions_file = base_dir + "/permissions/permissions.txt";
static std::string app_icon_path = "/data/data/com.termux/files/usr/share/icons/hicolor/64x64/apps/WebBrowser.png";

struct RecordItem {
    std::string time;
    std::string title;
    std::string url;
};
static std::vector<RecordItem> history_list;
static std::vector<RecordItem> bookmark_list;

struct PermissionItem {
    std::string origin;
    std::string perm_key;
    std::string decision; // "allow" or "deny"
    std::string time;
    int hit_count = 1;
};
static std::vector<PermissionItem> permission_list;
static std::string permission_policy = "ask"; // "ask", "deny"

struct DownloadCliItem {
    std::string filename;
    std::string url;
    std::string destination_path;
    guint64 received_bytes = 0;
    guint64 total_bytes = 0;
    double progress = 0.0;
    gint64 last_log_time_us = 0;
    guint64 last_log_bytes = 0;
    double speed_bps = 0.0;
    bool expect_image = false;
    WebKitDownload* wk_download = nullptr;
};

static std::vector<std::shared_ptr<DownloadCliItem>> active_cli_downloads;
static bool next_download_expects_image = false;

// 单窗口统一内嵌设置与数据管理子页面（Firefox 风格 about:preferences）
static GtkWidget* preferences_page = nullptr;
static GtkWidget* preferences_sidebar = nullptr;
static GtkWidget* preferences_stack = nullptr;
static GtkWidget* pref_right_scroll = nullptr;
static std::vector<std::string> pref_back_stack;
static std::vector<std::string> pref_forward_stack;
static std::string pref_current_page = "general";
static bool pref_navigating_history = false;
static GtkWidget* pref_data_toolbar = nullptr;
static bool pref_syncing_ui = false;
static bool pref_any_dirty = false;
static bool pref_history_loaded = false;
static bool pref_bookmarks_loaded = false;
static bool pref_cookies_loaded = false;
static bool pref_perms_loaded = false;
static GtkWidget* pref_theme_combo = nullptr;
static GtkWidget* pref_lang_combo = nullptr;
static GtkWidget* pref_zoom_scale = nullptr;
static GtkWidget* pref_download_dir_entry = nullptr;
static GtkWidget* pref_gen_action_bar = nullptr;
static GtkWidget* pref_home_bg_combo = nullptr;
static GtkWidget* pref_home_wp_title_lbl = nullptr;
static GtkWidget* pref_home_wp_row = nullptr;
static GtkWidget* pref_home_wp_label = nullptr;
static GtkWidget* pref_home_wp_btn = nullptr;
static GtkWidget* pref_home_wp_del_btn = nullptr;
static GtkWidget* pref_home_preview_da = nullptr;
static GdkPixbuf* pref_home_preview_pixbuf = nullptr;
static GtkWidget* pref_home_opacity_scale = nullptr;
static GtkWidget* pref_home_bookmarks_check = nullptr;
static GtkWidget* pref_home_action_bar = nullptr;
static std::string pref_pending_wallpaper_file = "";
static std::string pref_home_preview_loaded_file = "";
static GdkPixbuf* cached_app_icon_14 = nullptr;
static GdkPixbuf* cached_app_icon_52 = nullptr;
static GdkPixbuf* cached_app_icon_64 = nullptr;

static GdkPixbuf* get_cached_app_icon(int size_px) {
    GdkPixbuf** slot = (size_px == 14) ? &cached_app_icon_14
                     : ((size_px == 52) ? &cached_app_icon_52
                     : ((size_px == 64) ? &cached_app_icon_64 : nullptr));
    if (slot && *slot) return *slot;
    GdkPixbuf* pb = gdk_pixbuf_new_from_file_at_scale(app_icon_path.c_str(), size_px, size_px, TRUE, NULL);
    if (slot && pb) *slot = pb;
    return pb;
}
static GtkWidget* pref_search_combo = nullptr;
static GtkWidget* pref_search_list_box = nullptr;
static GtkWidget* pref_custom_search_name_entry = nullptr;
static GtkWidget* pref_custom_search_url_entry = nullptr;
static GtkWidget* pref_add_se_btn = nullptr;
static GtkWidget* pref_srch_action_bar = nullptr;
static GtkWidget* pref_cookie_combo = nullptr;
static GtkWidget* pref_media_check = nullptr;
static GtkWidget* pref_tls_check = nullptr;
static GtkWidget* pref_ad_check = nullptr;
static GtkTextBuffer* pref_ad_buf = nullptr;
static GtkWidget* pref_priv_action_bar = nullptr;
static GtkWidget* pref_js_check = nullptr;
static GtkWidget* pref_webgl_check = nullptr;
static GtkWidget* pref_smooth_scroll_check = nullptr;
static GtkWidget* pref_auto_images_check = nullptr;
static GtkWidget* pref_page_cache_check = nullptr;
static GtkWidget* pref_webaudio_check = nullptr;
static GtkWidget* pref_inspector_check = nullptr;
static GtkWidget* pref_sniffer_check = nullptr;
static GtkWidget* pref_auto_clear_cache_check = nullptr;
static GtkWidget* pref_dev_action_bar = nullptr;

static GtkListStore* history_store = nullptr;
static GtkListStore* cookie_store = nullptr;
static std::vector<SoupCookie*> cached_cookies;
static GtkWidget* pref_perm_policy_combo = nullptr;
static GtkListStore* perm_store = nullptr;
static GtkWidget* pref_back_to_privacy_btn = nullptr;

static GtkListStore* bookmark_store = nullptr;

static GtkWidget* bm_popover = nullptr;
static GtkWidget* bm_popover_listbox = nullptr;
static GtkWidget* bm_popover_title = nullptr;
static GtkWidget* bm_popover_manage_btn = nullptr;
static GtkWidget* btn_bookmarks_menu = nullptr;

static GtkWidget* hist_popover = nullptr;
static GtkWidget* hist_popover_listbox = nullptr;
static GtkWidget* hist_popover_title = nullptr;
static GtkWidget* hist_popover_manage_btn = nullptr;
static GtkWidget* btn_history_menu = nullptr;

static GtkWidget* sniffer_popover = nullptr;
static GtkWidget* sniffer_popover_listbox = nullptr;
static GtkWidget* sniffer_popover_title = nullptr;
static GtkWidget* sniffer_popover_refresh_btn = nullptr;
static GtkWidget* btn_sniffer_menu = nullptr;

static GtkWidget* record_multi_button = nullptr;
static GtkWidget* record_select_all_button = nullptr;
static GtkWidget* record_invert_button = nullptr;
static GtkWidget* record_delete_button = nullptr;
static GtkWidget* record_copy_button = nullptr;
static GCancellable* cookie_fetch_cancellable = nullptr;
static bool record_multi_mode = false;
static std::vector<GtkTreeViewColumn*> record_selection_columns;

static std::string settings_file = base_dir + "/settings.conf";
static std::string ui_theme = "light"; // "light", "dark"
static std::string ui_language = "zh"; // "zh", "en", "zh-TW"
static std::string home_bg_mode = "default"; // "default", "red", "orange", "yellow", "green", "cyan", "blue", "purple", "black", "white", "custom"
static std::string home_wallpaper_file = ""; // relative filename inside base_dir/home/
static double home_search_opacity = 90.0; // 10.0 - 100.0
static bool home_show_bookmarks = true;
struct CustomSearchEngine {
    std::string id;
    std::string name;
    std::string search_url;
};
static std::vector<CustomSearchEngine> custom_search_engines;
static std::string search_engines_file = base_dir + "/search_engines.txt";
static std::string search_engine = ""; // empty or custom id (no built-in default)
static std::string cookie_policy = "always"; // "always", "no_third_party", "never"
static bool ignore_tls_errors = true;
static bool adblock_enabled = false;
static std::string adblock_rules_text;
static GtkWidget* adblock_status_lbl = nullptr;
static std::string download_dir = "/data/data/com.termux/files/home/Downloads";
static GtkCssProvider* app_css = nullptr;
static bool app_css_installed = false;
static GtkWidget* main_window = nullptr;
static GtkWidget* btn_back = nullptr;
static GtkWidget* btn_forward = nullptr;
static GtkWidget* btn_refresh = nullptr;
static GtkWidget* icon_refresh = nullptr;
static GtkWidget* btn_bookmark = nullptr;
static GtkWidget* icon_bookmark = nullptr;
static GtkWidget* btn_settings = nullptr;
static bool javascript_enabled = true;
static bool webgl_enabled = true;
static bool smooth_scrolling_enabled = true;
static bool auto_load_images = true;
static bool page_cache_enabled = true;
static bool webaudio_enabled = true;
static bool developer_extras_enabled = true;
static bool media_requires_gesture = true;
static bool resource_sniffer_enabled = true;
static bool auto_clear_cache_on_exit = false;
static double page_zoom_percent = 50.0;

// 语言翻译辅助函数支持 zh, zh-TW, en
const char* tr_full(const char* zh, const char* zh_tw, const char* en) {
    if (ui_language == "en") return en;
    if (ui_language == "zh-TW") return zh_tw;
    return zh;
}

const char* get_page_type(GtkWidget* page) {
    if (!page || !GTK_IS_WIDGET(page)) return "";
    const char* type = static_cast<const char*>(g_object_get_data(G_OBJECT(page), "wb_page_type"));
    return type ? type : "";
}

GtkWidget* get_webview_from_page(GtkWidget* page) {
    if (!page || !GTK_IS_CONTAINER(page)) return nullptr;
    if (strcmp(get_page_type(page), "web") != 0) return nullptr;
    GList* children = gtk_container_get_children(GTK_CONTAINER(page));
    if (children) {
        GtkWidget* webview = GTK_WIDGET(children->data);
        g_list_free(children);
        return WEBKIT_IS_WEB_VIEW(webview) ? webview : nullptr;
    }
    return nullptr;
}

GtkWidget* get_current_page_widget() {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return nullptr;
    int page_idx = gtk_notebook_get_current_page(GTK_NOTEBOOK(notebook));
    if (page_idx == -1) return nullptr;
    return gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), page_idx);
}

GtkWidget* get_current_webview() {
    return get_webview_from_page(get_current_page_widget());
}

std::string now_time_string() {
    time_t now = time(0);
    struct tm* tm_info = localtime(&now);
    char time_buf[64] = "0000-00-00 00:00:00";
    if (tm_info) strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info);
    return time_buf;
}

static void clear_dir_contents(const std::string& dir_path) {
    GDir* dir = g_dir_open(dir_path.c_str(), 0, NULL);
    if (!dir) return;
    const gchar* name = nullptr;
    while ((name = g_dir_read_name(dir)) != nullptr) {
        std::string full = dir_path + "/" + name;
        struct stat st{};
        if (stat(full.c_str(), &st) == 0 && S_ISDIR(st.st_mode)) {
            clear_dir_contents(full);
            g_rmdir(full.c_str());
        } else {
            g_unlink(full.c_str());
        }
    }
    g_dir_close(dir);
}

void ensure_dir_recursive(const std::string& path) {
    if (path.empty()) return;
    std::string current;
    for (size_t i = 0; i < path.size(); ++i) {
        current.push_back(path[i]);
        if (path[i] == '/' || i + 1 == path.size()) {
            if (current.size() > 1) mkdir(current.c_str(), 0777);
        }
    }
}

std::string sanitize_field(const std::string& input) {
    std::string out = input;
    for (char& c : out) {
        if (c == '|' || c == '\n' || c == '\r') c = ' ';
    }
    return out;
}

std::string format_bytes(guint64 bytes) {
    char buf[64];
    if (bytes < 1024ULL) {
        snprintf(buf, sizeof(buf), "%llu B", (unsigned long long)bytes);
    } else if (bytes < 1024ULL * 1024ULL) {
        snprintf(buf, sizeof(buf), "%.1f KB", bytes / 1024.0);
    } else if (bytes < 1024ULL * 1024ULL * 1024ULL) {
        snprintf(buf, sizeof(buf), "%.2f MB", bytes / (1024.0 * 1024.0));
    } else {
        snprintf(buf, sizeof(buf), "%.2f GB", bytes / (1024.0 * 1024.0 * 1024.0));
    }
    return buf;
}

gboolean hide_status_callback(gpointer user_data) {
    if (status_overlay && GTK_IS_WIDGET(status_overlay))
        gtk_widget_hide(status_overlay);
    status_hide_timer = 0;
    return G_SOURCE_REMOVE;
}

void update_status_text(const char* text, gboolean auto_hide) {
    if (!status_overlay || !GTK_IS_LABEL(status_overlay)) return;
    if (!text || !*text) {
        gtk_label_set_text(GTK_LABEL(status_overlay), "");
        gtk_widget_hide(status_overlay);
        if (status_hide_timer > 0) {
            g_source_remove(status_hide_timer);
            status_hide_timer = 0;
        }
        return;
    }
    gtk_label_set_text(GTK_LABEL(status_overlay), text);
    gtk_widget_show(status_overlay);
    if (status_hide_timer > 0) {
        g_source_remove(status_hide_timer);
        status_hide_timer = 0;
    }
    if (auto_hide) status_hide_timer = g_timeout_add(1600, hide_status_callback, NULL);
}

static bool is_webview_visually_finished(WebKitWebView* wv) {
    if (!wv || !WEBKIT_IS_WEB_VIEW(wv)) return true;
    return GPOINTER_TO_INT(g_object_get_data(G_OBJECT(wv), "wb_load_finished_visually")) != 0;
}

static void set_webview_visually_finished(WebKitWebView* wv, bool finished) {
    if (!wv || !WEBKIT_IS_WEB_VIEW(wv)) return;
    g_object_set_data(G_OBJECT(wv), "wb_load_finished_visually", GINT_TO_POINTER(finished ? 1 : 0));
}

static double get_webview_max_progress(WebKitWebView* wv) {
    if (!wv || !WEBKIT_IS_WEB_VIEW(wv)) return 0.0;
    return GPOINTER_TO_INT(g_object_get_data(G_OBJECT(wv), "wb_load_max_progress_milli")) / 1000.0;
}

static void set_webview_max_progress(WebKitWebView* wv, double p) {
    if (!wv || !WEBKIT_IS_WEB_VIEW(wv)) return;
    int milli = (int)(std::max(0.0, std::min(1.0, p)) * 1000.0 + 0.5);
    g_object_set_data(G_OBJECT(wv), "wb_load_max_progress_milli", GINT_TO_POINTER(milli));
}

gboolean hide_progress_if_idle(gpointer) {
    GtkWidget* current = get_current_webview();
    if (progress_bar && GTK_IS_WIDGET(progress_bar) &&
        (!current || !webkit_web_view_is_loading(WEBKIT_WEB_VIEW(current)) ||
         is_webview_visually_finished(WEBKIT_WEB_VIEW(current)))) {
        gtk_widget_hide(progress_bar);
    }
    return G_SOURCE_REMOVE;
}

void on_progress_changed(WebKitWebView* web_view, GParamSpec* pspec, gpointer user_data) {
    if (!web_view || GTK_WIDGET(web_view) != get_current_webview() || !progress_bar) return;
    if (!webkit_web_view_is_loading(web_view) || is_webview_visually_finished(web_view)) {
        gtk_widget_hide(progress_bar);
        return;
    }
    double real_progress = webkit_web_view_get_estimated_load_progress(web_view);
    double prev_max = get_webview_max_progress(web_view);
    double monotonic = std::max(prev_max, real_progress);
    if (monotonic >= 0.999) {
        set_webview_max_progress(web_view, 1.0);
        set_webview_visually_finished(web_view, true);
        gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), 1.0);
        g_timeout_add(220, hide_progress_if_idle, NULL);
        return;
    }
    if (monotonic > prev_max) {
        set_webview_max_progress(web_view, monotonic);
    }
    gtk_widget_show(progress_bar);
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), monotonic);
    if (status_overlay && !gtk_widget_get_visible(status_overlay))
        update_status_text(tr_full("正在加载...", "正在載入...", "Loading..."), FALSE);
}

void on_is_loading_changed(WebKitWebView* web_view, GParamSpec*, gpointer) {
    if (!web_view || GTK_WIDGET(web_view) != get_current_webview()) return;
    update_navigation_state();
    if (!webkit_web_view_is_loading(web_view)) {
        set_webview_visually_finished(web_view, true);
        if (progress_bar && GTK_IS_WIDGET(progress_bar)) gtk_widget_hide(progress_bar);
        update_status_text(tr_full("完成", "完成", "Done"), TRUE);
    }
}

std::string url_encode(const std::string& value) {
    static const char hex[] = "0123456789ABCDEF";
    std::string encoded;
    for (unsigned char c : value) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' ||
            c == '.' || c == '~') {
            encoded.push_back(static_cast<char>(c));
        } else {
            encoded.push_back('%');
            encoded.push_back(hex[c >> 4]);
            encoded.push_back(hex[c & 15]);
        }
    }
    return encoded;
}

const CustomSearchEngine* find_custom_search_engine(const std::string& id) {
    for (const auto& ce : custom_search_engines) {
        if (ce.id == id) return &ce;
    }
    return nullptr;
}

void load_custom_search_engines() {
    custom_search_engines.clear();
    FILE* f = fopen(search_engines_file.c_str(), "r");
    if (!f) return;
    char buf[4096];
    while (fgets(buf, sizeof(buf), f)) {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
        size_t p1 = line.find('|');
        if (p1 == std::string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == std::string::npos) continue;
        CustomSearchEngine ce{
            line.substr(0, p1),
            line.substr(p1 + 1, p2 - p1 - 1),
            line.substr(p2 + 1)
        };
        if (!ce.id.empty() && !ce.name.empty() && !ce.search_url.empty()) {
            custom_search_engines.push_back(ce);
        }
    }
    fclose(f);
}

void save_custom_search_engines() {
    FILE* f = fopen(search_engines_file.c_str(), "w");
    if (!f) return;
    for (const auto& ce : custom_search_engines) {
        fprintf(f, "%s|%s|%s\n",
            sanitize_field(ce.id).c_str(),
            sanitize_field(ce.name).c_str(),
            sanitize_field(ce.search_url).c_str());
    }
    fclose(f);
}

std::string trim_whitespace(const std::string& str) {
    size_t start = 0;
    while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start]))) ++start;
    size_t end = str.size();
    while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1]))) --end;
    return str.substr(start, end - start);
}

bool has_search_engine() {
    return !search_engine.empty() && find_custom_search_engine(search_engine) != nullptr;
}

std::string get_search_url_prefix() {
    if (const auto* ce = find_custom_search_engine(search_engine)) {
        if (!ce->search_url.empty()) return ce->search_url;
    }
    return "";
}

bool has_explicit_url_scheme(const std::string& s) {
    if (s.find("://") != std::string::npos) return true;
    static const char* no_slash_schemes[] = {
        "about:", "data:", "javascript:", "blob:", "view-source:", "mailto:", "file:"
    };
    for (const char* sch : no_slash_schemes) {
        size_t len = strlen(sch);
        if (s.size() >= len && g_ascii_strncasecmp(s.c_str(), sch, len) == 0) {
            return true;
        }
    }
    return false;
}

std::string get_search_url(const std::string& query) {
    std::string prefix = get_search_url_prefix();
    if (prefix.empty()) return "";
    std::string encoded = url_encode(query);
    size_t ph = prefix.find("%s");
    if (ph != std::string::npos) {
        prefix.replace(ph, 2, encoded);
        return prefix;
    }
    return prefix + encoded;
}

std::string resolve_input(const char* input) {
    std::string s = trim_whitespace(input ? input : "");
    if (s.empty()) return "";
    if (s.find(" ") == std::string::npos) {
        if (has_explicit_url_scheme(s)) return s;
        if (s.find(".") != std::string::npos) return "https://" + s;
    }
    return get_search_url(s);
}

void read_records(const std::string& file, std::vector<RecordItem>& list) {
    list.clear();
    FILE* f = fopen(file.c_str(), "r");
    if (f) {
        char buf[4096];
        while (fgets(buf, sizeof(buf), f)) {
            std::string line(buf);
            while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
            size_t pos1 = line.find('|');
            if (pos1 == std::string::npos) continue;
            size_t pos2 = line.find('|', pos1 + 1);
            if (pos2 != std::string::npos) {
                list.push_back({ line.substr(0, pos1), line.substr(pos1 + 1, pos2 - pos1 - 1), line.substr(pos2 + 1) });
            }
        }
        fclose(f);
    }
}

void write_records(const std::string& file, const std::vector<RecordItem>& list) {
    FILE* f = fopen(file.c_str(), "w");
    if (f) {
        for (const auto& item : list) {
            fprintf(f, "%s|%s|%s\n", item.time.c_str(), item.title.c_str(), item.url.c_str());
        }
        fclose(f);
    }
}

void refresh_history_ui();
void add_tab(const char* url);
static void replace_home_tab_with_web(GtkWidget* home_page, const char* url);

static void navigate_in_current_or_new_tab(const char* url) {
    if (!url || !*url) return;
    GtkWidget* cur_page = get_current_page_widget();
    if (cur_page && strcmp(get_page_type(cur_page), "home") == 0) {
        replace_home_tab_with_web(cur_page, url);
        return;
    }
    GtkWidget* cur_wv = get_webview_from_page(cur_page);
    if (cur_wv) {
        webkit_web_view_load_uri(WEBKIT_WEB_VIEW(cur_wv), url);
    } else {
        add_tab(url);
    }
}


void save_history(const char* url, const char* title) {
    if (!url || strstr(url, "about:blank") || strstr(url, "data:text/html")) return;
    std::string t = (title && strlen(title) > 0) ? title : url;
    t = sanitize_field(t);
    history_list.push_back({now_time_string(), t, url});
    write_records(history_file, history_list);
    refresh_history_ui();
}

void add_tab(const char* url);

gboolean on_decide_policy(WebKitWebView* web_view, WebKitPolicyDecision* decision, WebKitPolicyDecisionType type, gpointer user_data) {
    if (type == WEBKIT_POLICY_DECISION_TYPE_NEW_WINDOW_ACTION) {
        WebKitNavigationPolicyDecision* nav_decision = WEBKIT_NAVIGATION_POLICY_DECISION(decision);
        WebKitNavigationAction* action = webkit_navigation_policy_decision_get_navigation_action(nav_decision);
        WebKitURIRequest* request = webkit_navigation_action_get_request(action);
        const gchar* uri = webkit_uri_request_get_uri(request);

        if (uri && *uri) {
            webkit_policy_decision_ignore(decision);
            add_tab(uri);
            return TRUE;
        }
    } else if (type == WEBKIT_POLICY_DECISION_TYPE_RESPONSE) {
        WebKitResponsePolicyDecision* resp_decision = WEBKIT_RESPONSE_POLICY_DECISION(decision);
        if (!webkit_response_policy_decision_is_mime_type_supported(resp_decision)) {
            webkit_policy_decision_download(decision);
            return TRUE;
        }
    }
    return FALSE;
}

enum RecordColumns { REC_TEXT = 0, REC_URL = 1, REC_TIME = 2, REC_SELECTED = 3, REC_INDEX = 4 };

void apply_privacy_and_security_policies() {
    if (data_manager) {
        webkit_website_data_manager_set_tls_errors_policy(
            data_manager,
            ignore_tls_errors ? WEBKIT_TLS_ERRORS_POLICY_IGNORE : WEBKIT_TLS_ERRORS_POLICY_FAIL
        );
    }
    if (cookie_manager) {
        WebKitCookieAcceptPolicy policy = WEBKIT_COOKIE_POLICY_ACCEPT_ALWAYS;
        if (cookie_policy == "no_third_party") policy = WEBKIT_COOKIE_POLICY_ACCEPT_NO_THIRD_PARTY;
        else if (cookie_policy == "never") policy = WEBKIT_COOKIE_POLICY_ACCEPT_NEVER;
        webkit_cookie_manager_set_accept_policy(cookie_manager, policy);
    }
}

std::string build_adblock_rule_regex(const std::string& raw_rule) {
    std::string r = trim_whitespace(raw_rule);
    if (r.empty() || r[0] == '#' || r[0] == '!') return "";
    if (r.size() >= 2 && r[0] == '|' && r[1] == '|') r = r.substr(2);
    if (!r.empty() && r.back() == '^') r.pop_back();
    if (r.empty()) return "";

    std::string regex;
    for (char c : r) {
        if (c == '*') {
            regex += ".*";
        } else if (c == '.' || c == '+' || c == '?' || c == '(' || c == ')' ||
                   c == '[' || c == ']' || c == '{' || c == '}' || c == '^' ||
                   c == '$' || c == '|' || c == '\\') {
            regex.push_back('\\');
            regex.push_back(c);
        } else {
            regex.push_back(c);
        }
    }
    return ".*" + regex + ".*";
}

std::string json_escape_str(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '"') out += "\\\"";
        else if (c == '\n' || c == '\r') continue;
        else out.push_back(c);
    }
    return out;
}

void load_adblock_rules() {
    adblock_rules_text.clear();
    FILE* f = fopen(adblock_file.c_str(), "r");
    if (!f) return;
    char buf[4096];
    while (fgets(buf, sizeof(buf), f)) {
        adblock_rules_text += buf;
    }
    fclose(f);
}

void save_adblock_rules(const std::string& text) {
    adblock_rules_text = text;
    FILE* f = fopen(adblock_file.c_str(), "w");
    if (f) {
        fwrite(text.data(), 1, text.size(), f);
        fclose(f);
    }
}

void on_adblock_filter_saved(GObject* source, GAsyncResult* res, gpointer) {
    GError* err = nullptr;
    WebKitUserContentFilter* filter = webkit_user_content_filter_store_save_finish(
        WEBKIT_USER_CONTENT_FILTER_STORE(source), res, &err);
    if (filter) {
        if (user_content_manager) {
            webkit_user_content_manager_remove_all_filters(user_content_manager);
            webkit_user_content_manager_add_filter(user_content_manager, filter);
        }
        webkit_user_content_filter_unref(filter);
    }
    if (err) {
        g_error_free(err);
    }
}

void apply_adblock_rules() {
    if (!user_content_manager) return;
    if (!adblock_enabled) {
        webkit_user_content_manager_remove_all_filters(user_content_manager);
        if (adblock_status_lbl && GTK_IS_LABEL(adblock_status_lbl)) {
            gtk_label_set_text(GTK_LABEL(adblock_status_lbl),
                tr_full("广告拦截已关闭", "廣告攔截已關閉", "Ad blocker is disabled"));
        }
        return;
    }

    std::vector<std::string> regexes;
    std::istringstream iss(adblock_rules_text);
    std::string line;
    while (std::getline(iss, line)) {
        std::string rx = build_adblock_rule_regex(line);
        if (!rx.empty()) regexes.push_back(rx);
    }

    if (regexes.empty()) {
        webkit_user_content_manager_remove_all_filters(user_content_manager);
        if (adblock_status_lbl && GTK_IS_LABEL(adblock_status_lbl)) {
            gtk_label_set_text(GTK_LABEL(adblock_status_lbl),
                tr_full("当前无规则", "目前無規則", "No rules yet"));
        }
        return;
    }

    std::string json = "[";
    for (size_t i = 0; i < regexes.size(); ++i) {
        if (i > 0) json += ",";
        json += "{\"trigger\":{\"url-filter\":\"" + json_escape_str(regexes[i]) + "\"},\"action\":{\"type\":\"block\"}}";
    }
    json += "]";

    if (content_filter_store) {
        GBytes* bytes = g_bytes_new(json.data(), json.size());
        webkit_user_content_filter_store_save(content_filter_store, "user_adblock", bytes, NULL, on_adblock_filter_saved, NULL);
        g_bytes_unref(bytes);
    }
    if (adblock_status_lbl && GTK_IS_LABEL(adblock_status_lbl)) {
        std::string msg = tr_full("已启用 ", "已啟用 ", "Active: ") + std::to_string(regexes.size()) + tr_full(" 条拦截规则", " 條攔截規則", " rules");
        gtk_label_set_text(GTK_LABEL(adblock_status_lbl), msg.c_str());
    }
}

void apply_app_theme() {
    if (!app_css) app_css = gtk_css_provider_new();
    const char* css_light =
        "window, popover { background-color: #f9f9fb; color: #15141a; }"
        "button { background-image: none; background-color: #f0f0f4; color: #15141a; border: 1px solid #cfcfd8; border-radius: 6px; padding: 5px 10px; }"
        "button:hover { background-color: #e0e0e6; }"
        "button:active { background-color: #d0d0d8; }"
        "button:focus { outline-style: none; }"
        "button.flat { background-color: transparent; border-color: transparent; }"
        "button:disabled { color: #9b9ba8; }"
        "button.flat:hover { background-color: #e0e0e6; }"
        "button.flat:disabled { color: #9b9ba8; background-color: transparent; }"
        ".tab-strip { background-color: #f0f0f4; padding: 5px 8px; border-bottom: 1px solid #d7d7de; }"
        ".tab-pill { background-color: transparent; border-radius: 7px; padding: 2px 4px; }"
        ".tab-pill:hover { background-color: #e3e3ea; }"
        ".tab-pill-active { background-color: #ffffff; border: 1px solid #d2d2db; border-radius: 7px; padding: 2px 4px; }"
        ".nav-toolbar { background-color: #ffffff; border-bottom: 1px solid #dcdce4; padding: 6px 8px; }"
        ".omnibox { background-color: #f0f0f4; color: #15141a; border: 1px solid transparent; border-radius: 6px; padding: 5px 10px; }"
        ".omnibox:focus { background-color: #ffffff; border-color: #0060df; }"
        ".fx-sidebar { background-color: #f9f9fb; border-right: 1px solid #e0e0e6; padding: 12px 8px; }"
        ".fx-sidebar row { border-radius: 6px; padding: 8px 12px; margin: 2px 0; background-color: transparent; }"
        ".fx-sidebar row:selected { background-color: #e0ecff; color: #0060df; font-weight: bold; }"
        ".fx-page-title { font-size: 20px; font-weight: bold; }"
        ".fx-section-title { font-size: 14px; font-weight: bold; margin-bottom: 4px; }"
        ".fx-card { background-color: #ffffff; border: 1px solid #e0e0e6; border-radius: 8px; padding: 16px; }"
        "entry, textview, text, treeview, list { background-color: #ffffff; color: #15141a; }"
        "checkbutton, radiobutton, label { color: #15141a; }"
        "frame { border-color: #dcdce4; }"
        "scrolledwindow { background-color: #f9f9fb; }"
        "scale trough { background-color: #d7d7de; }"
        "menu { background-color: #ffffff; color: #15141a; border: 1px solid #cfcfd8; padding: 4px; }"
        "menu menuitem { padding: 6px 12px; border-radius: 4px; color: #15141a; background-color: transparent; }"
        "menu menuitem:hover { background-image: none; background-color: #e0ecff; color: #0060df; }"
        "menu menuitem:hover label { color: #0060df; }"
        "menu menuitem:disabled, menu menuitem:disabled label { color: #9b9ba8; }"
        "menu separator { background-color: #e0e0e6; min-height: 1px; margin: 4px 6px; }"
        "menu arrow { min-width: 14px; min-height: 14px; padding: 2px; color: #5b5b66; }";
    const char* css_dark =
        "window, popover { background-color: #1c1b22; color: #fbfbfe; }"
        "button { background-image: none; background-color: #2b2a33; color: #fbfbfe; border: 1px solid #42414d; border-radius: 6px; padding: 5px 10px; }"
        "button:hover { background-color: #3a3944; }"
        "button:active { background-color: #4a4957; }"
        "button:focus { outline-style: none; }"
        "button.flat { background-color: transparent; border-color: transparent; }"
        "button:disabled { color: #6e6d7a; }"
        "button.flat:hover { background-color: #383742; }"
        "button.flat:disabled { color: #6e6d7a; background-color: transparent; }"
        ".tab-strip { background-color: #1c1b22; padding: 5px 8px; border-bottom: 1px solid #2b2a33; }"
        ".tab-pill { background-color: transparent; border-radius: 7px; padding: 2px 4px; }"
        ".tab-pill:hover { background-color: #2c2b35; }"
        ".tab-pill-active { background-color: #42414d; border: 1px solid #525160; border-radius: 7px; padding: 2px 4px; }"
        ".nav-toolbar { background-color: #2b2a33; border-bottom: 1px solid #1c1b22; padding: 6px 8px; }"
        ".omnibox { background-color: #1c1b22; color: #fbfbfe; border: 1px solid transparent; border-radius: 6px; padding: 5px 10px; }"
        ".omnibox:focus { background-color: #23222b; border-color: #00ddff; }"
        ".fx-sidebar { background-color: #1c1b22; border-right: 1px solid #32313c; padding: 12px 8px; }"
        ".fx-sidebar row { border-radius: 6px; padding: 8px 12px; margin: 2px 0; background-color: transparent; }"
        ".fx-sidebar row:selected { background-color: #283a4e; color: #75d8ff; font-weight: bold; }"
        ".fx-page-title { font-size: 20px; font-weight: bold; }"
        ".fx-section-title { font-size: 14px; font-weight: bold; margin-bottom: 4px; }"
        ".fx-card { background-color: #23222b; border: 1px solid #383745; border-radius: 8px; padding: 16px; }"
        "entry, textview, text, treeview, list { background-color: #23222b; color: #fbfbfe; }"
        "checkbutton, radiobutton, label { color: #fbfbfe; }"
        "frame { border-color: #383745; }"
        "scrolledwindow { background-color: #1c1b22; }"
        "scale trough { background-color: #3a3944; }"
        "menu { background-color: #2b2a33; color: #fbfbfe; border: 1px solid #42414d; padding: 4px; }"
        "menu menuitem { padding: 6px 12px; border-radius: 4px; color: #fbfbfe; background-color: transparent; }"
        "menu menuitem:hover { background-image: none; background-color: #0060df; color: #ffffff; }"
        "menu menuitem:hover label { color: #ffffff; }"
        "menu menuitem:disabled, menu menuitem:disabled label { color: #6e6d7a; }"
        "menu separator { background-color: #42414d; min-height: 1px; margin: 4px 6px; }"
        "menu arrow { min-width: 14px; min-height: 14px; padding: 2px; color: #cfcfd8; }";
    gtk_css_provider_load_from_data(app_css, ui_theme == "dark" ? css_dark : css_light, -1, NULL);
    GdkScreen* screen = gdk_screen_get_default();
    if (screen && !app_css_installed) {
        gtk_style_context_add_provider_for_screen(screen, GTK_STYLE_PROVIDER(app_css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        app_css_installed = true;
    }
    // 采用标准 GTK 深浅色偏好信号：支持 prefers-color-scheme 的网页会自然适配，不支持的保持原样，不强行覆盖网页样式
    GtkSettings* settings = gtk_settings_get_default();
    if (settings) g_object_set(settings, "gtk-application-prefer-dark-theme", ui_theme == "dark", NULL);
    if (main_window) gtk_widget_queue_draw(main_window);
}

void update_navigation_state(GtkWidget* explicit_page) {
    GtkWidget* cur_page = explicit_page ? explicit_page : get_current_page_widget();
    const char* ptype = get_page_type(cur_page);

    if (strcmp(ptype, "home") == 0) {
        if (btn_back) { gtk_widget_set_sensitive(btn_back, FALSE); gtk_widget_queue_draw(btn_back); }
        if (btn_forward) { gtk_widget_set_sensitive(btn_forward, FALSE); gtk_widget_queue_draw(btn_forward); }
        if (btn_refresh) {
            gtk_widget_show(btn_refresh);
            gtk_widget_set_sensitive(btn_refresh, TRUE);
            set_vector_icon_type(icon_refresh, ICON_REFRESH);
            gtk_widget_set_tooltip_text(btn_refresh, tr_full("刷新主页", "重新整理主頁", "Reload home"));
        }
        if (btn_bookmark) gtk_widget_hide(btn_bookmark);
        if (btn_sniffer_menu) gtk_widget_hide(btn_sniffer_menu);
        return;
    }

    if (strcmp(ptype, "preferences") == 0) {
        if (btn_back) {
            gtk_widget_set_sensitive(btn_back, !pref_back_stack.empty());
            gtk_widget_queue_draw(btn_back);
        }
        if (btn_forward) {
            gtk_widget_set_sensitive(btn_forward, !pref_forward_stack.empty());
            gtk_widget_queue_draw(btn_forward);
        }
        const bool is_data_subpage = (pref_current_page == "history" || pref_current_page == "bookmarks" || pref_current_page == "cookies" || pref_current_page == "permissions");
        if (btn_refresh) {
            if (is_data_subpage) {
                gtk_widget_show(btn_refresh);
                gtk_widget_set_sensitive(btn_refresh, TRUE);
                set_vector_icon_type(icon_refresh, ICON_REFRESH);
                gtk_widget_set_tooltip_text(btn_refresh, tr_full("刷新当前列表", "重新整理目前列表", "Refresh list"));
            } else {
                gtk_widget_hide(btn_refresh);
            }
        }
        if (btn_bookmark) gtk_widget_hide(btn_bookmark);
        if (btn_sniffer_menu) gtk_widget_hide(btn_sniffer_menu);
        return;
    }

    GtkWidget* wv = get_webview_from_page(cur_page);
    if (!wv) return;

    WebKitWebView* webview = WEBKIT_WEB_VIEW(wv);
    if (btn_back) {
        gtk_widget_set_sensitive(btn_back, webkit_web_view_can_go_back(webview));
        gtk_widget_queue_draw(btn_back);
    }
    if (btn_forward) {
        gtk_widget_set_sensitive(btn_forward, webkit_web_view_can_go_forward(webview));
        gtk_widget_queue_draw(btn_forward);
    }
    if (btn_refresh) {
        gtk_widget_show(btn_refresh);
        gtk_widget_set_sensitive(btn_refresh, TRUE);
        const gboolean is_loading = webkit_web_view_is_loading(webview) && !is_webview_visually_finished(webview);
        set_vector_icon_type(icon_refresh, is_loading ? ICON_CLOSE : ICON_REFRESH);
        gtk_widget_set_tooltip_text(btn_refresh, is_loading
            ? tr_full("停止加载", "停止載入", "Stop loading")
            : tr_full("刷新", "重新整理", "Reload"));
    }
    if (btn_sniffer_menu) {
        gtk_widget_set_visible(btn_sniffer_menu, resource_sniffer_enabled);
    }
    if (btn_bookmark) {
        gtk_widget_show(btn_bookmark);
        gtk_widget_set_sensitive(btn_bookmark, TRUE);
        const gchar* uri = webkit_web_view_get_uri(webview);
        bool bookmarked = false;
        if (uri && *uri) {
            for (const auto& item : bookmark_list) {
                if (item.url == uri) { bookmarked = true; break; }
            }
        }
        set_vector_icon_type(icon_bookmark, bookmarked ? ICON_STAR_FILLED : ICON_STAR_OUTLINE);
        gtk_widget_set_tooltip_text(btn_bookmark, bookmarked
            ? tr_full("已收藏此页面", "已收藏此頁面", "Bookmarked")
            : tr_full("收藏当前页面", "收藏目前頁面", "Bookmark this page"));
    }
}

void apply_ui_language() {
    if (btn_back) gtk_widget_set_tooltip_text(btn_back, tr_full("后退", "後退", "Back"));
    if (btn_forward) gtk_widget_set_tooltip_text(btn_forward, tr_full("前进", "前進", "Forward"));
    if (btn_bookmarks_menu) gtk_widget_set_tooltip_text(btn_bookmarks_menu, tr_full("书签", "書籤", "Bookmarks"));
    if (btn_history_menu) gtk_widget_set_tooltip_text(btn_history_menu, tr_full("历史记录", "歷史記錄", "History"));
    if (btn_settings) gtk_widget_set_tooltip_text(btn_settings, tr_full("设置", "設定", "Settings"));
    if (url_entry) gtk_entry_set_placeholder_text(GTK_ENTRY(url_entry), tr_full("搜索或输入网址", "搜尋或輸入網址", "Search or enter address"));
    if (bm_popover_title) gtk_label_set_text(GTK_LABEL(bm_popover_title), tr_full("书签", "書籤", "Bookmarks"));
    if (bm_popover_manage_btn) gtk_button_set_label(GTK_BUTTON(bm_popover_manage_btn), tr_full("打开书签管理", "開啟書籤管理", "Open Bookmarks Manager"));
    if (hist_popover_title) gtk_label_set_text(GTK_LABEL(hist_popover_title), tr_full("历史记录", "歷史記錄", "History"));
    if (hist_popover_manage_btn) gtk_button_set_label(GTK_BUTTON(hist_popover_manage_btn), tr_full("打开历史管理", "開啟歷史管理", "Open History Manager"));
    if (btn_sniffer_menu) gtk_widget_set_tooltip_text(btn_sniffer_menu, tr_full("资源嗅探", "資源嗅探", "Resource Sniffer"));
    if (sniffer_popover_title) gtk_label_set_text(GTK_LABEL(sniffer_popover_title), tr_full("资源嗅探", "資源嗅探", "Resource Sniffer"));
    if (sniffer_popover_refresh_btn) gtk_widget_set_tooltip_text(sniffer_popover_refresh_btn, tr_full("刷新嗅探列表", "重新整理嗅探列表", "Refresh sniffed resources"));

    if (main_window) gtk_window_set_title(GTK_WINDOW(main_window), "WebBrowser");
    if (web_context) {
        const char* zh_languages[] = {"zh-CN", "zh", "en", NULL};
        const char* zhtw_languages[] = {"zh-TW", "zh-HK", "zh", "en", NULL};
        const char* en_languages[] = {"en", "zh-CN", "zh", NULL};
        if (ui_language == "zh-TW") {
            webkit_web_context_set_preferred_languages(web_context, zhtw_languages);
        } else {
            webkit_web_context_set_preferred_languages(web_context, ui_language == "en" ? en_languages : zh_languages);
        }
    }
    update_navigation_state();
    sync_tab_bar();
    refresh_all_home_tabs();
}

void load_settings() {
    ui_theme = "light";
    ui_language = "zh";
    search_engine.clear();
    cookie_policy = "always";
    permission_policy = "ask";
    ignore_tls_errors = true;
    adblock_enabled = false;
    javascript_enabled = true;
    webgl_enabled = true;
    smooth_scrolling_enabled = true;
    auto_load_images = true;
    page_cache_enabled = true;
    webaudio_enabled = true;
    developer_extras_enabled = true;
    media_requires_gesture = true;
    resource_sniffer_enabled = true;
    auto_clear_cache_on_exit = false;
    home_bg_mode = "default";
    home_wallpaper_file.clear();
    home_search_opacity = 90.0;
    home_show_bookmarks = true;
    page_zoom_percent = 50.0;
    const char* xdg_dl = g_get_user_special_dir(G_USER_DIRECTORY_DOWNLOAD);
    if (xdg_dl && *xdg_dl) download_dir = xdg_dl;

    FILE* f = fopen(settings_file.c_str(), "r");
    if (!f) return;
    char buf[1024];
    while (fgets(buf, sizeof(buf), f)) {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = trim_whitespace(line.substr(0, eq));
        std::string value = trim_whitespace(line.substr(eq + 1));
        if (key == "theme" && (value == "light" || value == "dark")) ui_theme = value;
        else if (key == "language" && (value == "zh" || value == "en" || value == "zh-TW")) ui_language = value;
        else if (key == "search_engine") search_engine = (find_custom_search_engine(value) != nullptr) ? value : "";
        else if (key == "cookie_policy" && (value == "always" || value == "no_third_party" || value == "never")) cookie_policy = value;
        else if (key == "permission_policy" && (value == "ask" || value == "deny")) permission_policy = value;
        else if (key == "ignore_tls_errors") ignore_tls_errors = (value == "1");
        else if (key == "adblock_enabled") adblock_enabled = (value == "1");
        else if (key == "download_dir" && !value.empty()) download_dir = value;
        else if (key == "javascript_enabled") javascript_enabled = (value == "1");
        else if (key == "webgl_enabled") webgl_enabled = (value == "1");
        else if (key == "resource_sniffer_enabled") resource_sniffer_enabled = (value == "1");
        else if (key == "auto_clear_cache_on_exit") auto_clear_cache_on_exit = (value == "1");
        else if (key == "smooth_scrolling_enabled") smooth_scrolling_enabled = (value == "1");
        else if (key == "auto_load_images") auto_load_images = (value == "1");
        else if (key == "page_cache_enabled") page_cache_enabled = (value == "1");
        else if (key == "webaudio_enabled") webaudio_enabled = (value == "1");
        else if (key == "developer_extras_enabled") developer_extras_enabled = (value == "1");
        else if (key == "media_requires_gesture") media_requires_gesture = (value == "1");
        else if (key == "home_bg_mode" && !value.empty()) home_bg_mode = value;
        else if (key == "home_wallpaper_file") home_wallpaper_file = value;
        else if (key == "home_search_opacity") home_search_opacity = std::max(10.0, std::min(100.0, atof(value.c_str())));
        else if (key == "home_show_bookmarks") home_show_bookmarks = (value == "1");
        else if (key == "page_zoom_percent") page_zoom_percent = std::max(0.0, std::min(100.0, atof(value.c_str())));
    }
    fclose(f);
}

void save_settings() {
    FILE* f = fopen(settings_file.c_str(), "w");
    if (!f) return;
    fprintf(f, "theme=%s\nlanguage=%s\nsearch_engine=%s\ncookie_policy=%s\npermission_policy=%s\nignore_tls_errors=%d\nadblock_enabled=%d\ndownload_dir=%s\njavascript_enabled=%d\nwebgl_enabled=%d\nmedia_requires_gesture=%d\nsmooth_scrolling_enabled=%d\nauto_load_images=%d\npage_cache_enabled=%d\nwebaudio_enabled=%d\ndeveloper_extras_enabled=%d\nresource_sniffer_enabled=%d\nauto_clear_cache_on_exit=%d\nhome_bg_mode=%s\nhome_wallpaper_file=%s\nhome_search_opacity=%.0f\nhome_show_bookmarks=%d\npage_zoom_percent=%.0f\n",
        ui_theme.c_str(), ui_language.c_str(), search_engine.c_str(), cookie_policy.c_str(), permission_policy.c_str(),
        ignore_tls_errors ? 1 : 0, adblock_enabled ? 1 : 0, download_dir.c_str(),
        javascript_enabled ? 1 : 0, webgl_enabled ? 1 : 0, media_requires_gesture ? 1 : 0,
        (smooth_scrolling_enabled ? 1 : 0), (auto_load_images ? 1 : 0), (page_cache_enabled ? 1 : 0), (webaudio_enabled ? 1 : 0), (developer_extras_enabled ? 1 : 0), (resource_sniffer_enabled ? 1 : 0), (auto_clear_cache_on_exit ? 1 : 0),
        home_bg_mode.c_str(), home_wallpaper_file.c_str(), home_search_opacity, home_show_bookmarks ? 1 : 0, page_zoom_percent);
    fclose(f);
}

static std::string to_lower_ascii(std::string s) {
    for (char& c : s) c = (char)g_ascii_tolower((guchar)c);
    return s;
}

static std::string mime_to_image_ext(const std::string& raw_mime) {
    std::string m = to_lower_ascii(raw_mime);
    size_t semi = m.find(';');
    if (semi != std::string::npos) m = m.substr(0, semi);
    m = trim_whitespace(m);
    if (m == "image/jpeg" || m == "image/jpg" || m == "image/pjpeg") return ".jpg";
    if (m == "image/png" || m == "image/x-png") return ".png";
    if (m == "image/webp") return ".webp";
    if (m == "image/gif") return ".gif";
    if (m == "image/svg+xml") return ".svg";
    if (m == "image/avif") return ".avif";
    if (m == "image/bmp" || m == "image/x-ms-bmp") return ".bmp";
    if (m == "image/x-icon" || m == "image/vnd.microsoft.icon") return ".ico";
    if (m == "image/tiff") return ".tiff";
    return "";
}

static bool has_image_extension(const std::string& filename) {
    size_t dot = filename.rfind('.');
    if (dot == std::string::npos) return false;
    std::string ext = to_lower_ascii(filename.substr(dot));
    return ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".webp" ||
           ext == ".gif" || ext == ".svg" || ext == ".avif" || ext == ".bmp" ||
           ext == ".ico" || ext == ".tif" || ext == ".tiff";
}

static std::string extract_filename_from_url(const std::string& url) {
    if (url.empty()) return "";
    if (url.rfind("data:", 0) == 0 || url.rfind("blob:", 0) == 0) return "";
    std::string clean = url;
    size_t q = clean.find_first_of("?#");
    if (q != std::string::npos) clean = clean.substr(0, q);
    size_t slash = clean.rfind('/');
    if (slash != std::string::npos && slash + 1 < clean.size()) {
        return clean.substr(slash + 1);
    }
    return "";
}

static std::string make_unique_download_path(const std::string& dir, const std::string& raw_filename) {
    std::string clean_name = raw_filename.empty() ? "download" : raw_filename;
    for (char& c : clean_name) {
        if (c == '/' || c == '\\' || c == '\0') c = '_';
    }
    ensure_dir_recursive(dir);
    std::string base_path = dir;
    if (!base_path.empty() && base_path.back() != '/') base_path.push_back('/');

    std::string full = base_path + clean_name;
    struct stat st;
    if (stat(full.c_str(), &st) != 0) return full;

    size_t dot = clean_name.rfind('.');
    std::string stem = (dot != std::string::npos && dot > 0) ? clean_name.substr(0, dot) : clean_name;
    std::string ext = (dot != std::string::npos && dot > 0) ? clean_name.substr(dot) : "";
    for (int i = 1; i < 10000; ++i) {
        std::string candidate = base_path + stem + " (" + std::to_string(i) + ")" + ext;
        if (stat(candidate.c_str(), &st) != 0) return candidate;
    }
    return full;
}

static bool save_data_image_uri(const std::string& data_uri) {
    if (data_uri.rfind("data:", 0) != 0) return false;
    size_t comma = data_uri.find(',');
    if (comma == std::string::npos) return false;

    std::string header = to_lower_ascii(data_uri.substr(5, comma - 5));
    std::string payload = data_uri.substr(comma + 1);
    bool is_base64 = (header.find(";base64") != std::string::npos);
    size_t semi = header.find(';');
    std::string mime = (semi != std::string::npos) ? header.substr(0, semi) : header;
    mime = trim_whitespace(mime);

    std::string ext = mime_to_image_ext(mime);
    if (ext.empty()) {
        if (mime.rfind("image/", 0) == 0) ext = ".png";
        else return false;
    }

    std::string dest_path = make_unique_download_path(download_dir, "image" + ext);
    size_t slash = dest_path.rfind('/');
    std::string fname = (slash != std::string::npos) ? dest_path.substr(slash + 1) : dest_path;

    bool ok = false;
    gsize out_len = 0;
    if (is_base64) {
        guchar* decoded = g_base64_decode(payload.c_str(), &out_len);
        if (decoded && out_len > 0) {
            FILE* fp = fopen(dest_path.c_str(), "wb");
            if (fp) {
                ok = (fwrite(decoded, 1, out_len, fp) == out_len);
                fclose(fp);
            }
        }
        g_free(decoded);
    } else {
        gchar* unescaped = g_uri_unescape_string(payload.c_str(), nullptr);
        if (unescaped) {
            out_len = strlen(unescaped);
            FILE* fp = fopen(dest_path.c_str(), "wb");
            if (fp) {
                ok = (fwrite(unescaped, 1, out_len, fp) == out_len);
                fclose(fp);
            }
            g_free(unescaped);
        }
    }

    if (ok) {
        std::fprintf(stdout, "[Download] 下载完成: %s (%s) -> %s\n",
            fname.c_str(), format_bytes((guint64)out_len).c_str(), dest_path.c_str());
        std::fflush(stdout);
        update_status_text((std::string(tr_full("下载完成: ", "下載完成: ", "Download finished: ")) + fname).c_str(), TRUE);
    } else {
        update_status_text(tr_full("图片保存失败", "圖片儲存失敗", "Failed to save image"), TRUE);
    }
    return ok;
}

void on_download_started(WebKitWebContext*, WebKitDownload* download, gpointer) {
    if (!download) return;
    auto item = std::make_shared<DownloadCliItem>();
    item->last_log_time_us = g_get_monotonic_time();
    item->expect_image = next_download_expects_image;
    next_download_expects_image = false;
    item->wk_download = WEBKIT_DOWNLOAD(g_object_ref(download));

    WebKitURIRequest* req = webkit_download_get_request(download);
    const gchar* uri = req ? webkit_uri_request_get_uri(req) : nullptr;
    item->url = uri ? uri : "";
    std::string fallback_name = extract_filename_from_url(item->url);
    item->filename = fallback_name.empty() ? "download" : fallback_name;
    active_cli_downloads.push_back(item);

    auto* decide_holder = new std::shared_ptr<DownloadCliItem>(item);
    g_signal_connect_data(download, "decide-destination", G_CALLBACK(+[](WebKitDownload* dl, const gchar* suggested_filename, gpointer data) -> gboolean {
        auto* sp = static_cast<std::shared_ptr<DownloadCliItem>*>(data);
        auto item = *sp;
        WebKitURIResponse* resp = webkit_download_get_response(dl);
        const gchar* mime_cstr = resp ? webkit_uri_response_get_mime_type(resp) : nullptr;
        std::string mime = mime_cstr ? to_lower_ascii(mime_cstr) : "";

        if (item->expect_image &&
            (mime.rfind("text/html", 0) == 0 || mime.rfind("application/xhtml", 0) == 0)) {
            std::fprintf(stdout, "[Download] 保存图片失败: 服务器返回了网页 (%s) 而非图片 -> %s\n",
                mime.c_str(), item->url.c_str());
            std::fflush(stdout);
            update_status_text(tr_full("保存失败：目标返回的不是图片", "儲存失敗：目標傳回的不是圖片", "Save failed: target did not return an image"), TRUE);
            webkit_download_cancel(dl);
            return TRUE;
        }

        const gchar* resp_suggested = resp ? webkit_uri_response_get_suggested_filename(resp) : nullptr;
        std::string fname;
        if (suggested_filename && *suggested_filename) fname = suggested_filename;
        else if (resp_suggested && *resp_suggested) fname = resp_suggested;
        else fname = extract_filename_from_url(item->url);
        if (fname.empty()) fname = item->expect_image ? "image" : "download";

        std::string target_ext = mime_to_image_ext(mime);
        if (!target_ext.empty() && !has_image_extension(fname)) {
            size_t dot = fname.rfind('.');
            if (dot != std::string::npos && dot > 0) {
                std::string cur_ext = to_lower_ascii(fname.substr(dot));
                if (cur_ext == ".php" || cur_ext == ".asp" || cur_ext == ".aspx" ||
                    cur_ext == ".jsp" || cur_ext == ".cgi" || cur_ext == ".html" ||
                    cur_ext == ".htm" || cur_ext == ".do" || cur_ext == ".action") {
                    fname = fname.substr(0, dot);
                }
            }
            fname += target_ext;
        }

        std::string dest_path = make_unique_download_path(download_dir, fname);
        size_t slash = dest_path.rfind('/');
        item->destination_path = dest_path;
        item->filename = (slash != std::string::npos) ? dest_path.substr(slash + 1) : dest_path;
        gchar* file_uri = g_filename_to_uri(dest_path.c_str(), nullptr, nullptr);
        if (file_uri) {
            webkit_download_set_destination(dl, file_uri);
            g_free(file_uri);
        }
        std::fprintf(stdout, "[Download] 开始下载: %s\n  保存路径: %s\n  来源网址: %s\n",
            item->filename.c_str(), item->destination_path.c_str(), item->url.c_str());
        std::fflush(stdout);
        update_status_text((std::string(tr_full("开始下载: ", "開始下載: ", "Downloading: ")) + item->filename).c_str(), TRUE);
        return TRUE;
    }), decide_holder, +[](gpointer data, GClosure*) {
        delete static_cast<std::shared_ptr<DownloadCliItem>*>(data);
    }, (GConnectFlags)0);

    auto* recv_holder = new std::shared_ptr<DownloadCliItem>(item);
    g_signal_connect_data(download, "received-data", G_CALLBACK(+[](WebKitDownload* dl, guint64, gpointer data) {
        auto* sp = static_cast<std::shared_ptr<DownloadCliItem>*>(data);
        auto item = *sp;
        item->received_bytes = webkit_download_get_received_data_length(dl);
        item->progress = webkit_download_get_estimated_progress(dl);
        WebKitURIResponse* resp = webkit_download_get_response(dl);
        if (resp) {
            guint64 cl = webkit_uri_response_get_content_length(resp);
            if (cl > 0) item->total_bytes = cl;
        }
        gint64 now_us = g_get_monotonic_time();
        gint64 dt = now_us - item->last_log_time_us;
        if (dt >= 500000) {
            guint64 dbytes = (item->received_bytes >= item->last_log_bytes) ? (item->received_bytes - item->last_log_bytes) : 0;
            item->speed_bps = (double)dbytes / ((double)dt / (double)G_USEC_PER_SEC);
            item->last_log_time_us = now_us;
            item->last_log_bytes = item->received_bytes;

            std::string recv_str = format_bytes(item->received_bytes);
            std::string spd_str = format_bytes((guint64)std::max(0.0, item->speed_bps)) + "/s";
            if (item->total_bytes > 0) {
                int pct = (int)std::round(item->progress * 100.0);
                std::fprintf(stdout, "[Download] %s | %s / %s (%d%%) | %s\n",
                    item->filename.c_str(), recv_str.c_str(), format_bytes(item->total_bytes).c_str(), pct, spd_str.c_str());
            } else {
                std::fprintf(stdout, "[Download] %s | %s | %s\n",
                    item->filename.c_str(), recv_str.c_str(), spd_str.c_str());
            }
            std::fflush(stdout);
        }
    }), recv_holder, +[](gpointer data, GClosure*) {
        delete static_cast<std::shared_ptr<DownloadCliItem>*>(data);
    }, (GConnectFlags)0);

    auto* fin_holder = new std::shared_ptr<DownloadCliItem>(item);
    g_signal_connect_data(download, "finished", G_CALLBACK(+[](WebKitDownload* dl, gpointer data) {
        auto* sp = static_cast<std::shared_ptr<DownloadCliItem>*>(data);
        auto item = *sp;
        item->received_bytes = webkit_download_get_received_data_length(dl);
        if (item->total_bytes == 0) item->total_bytes = item->received_bytes;
        std::fprintf(stdout, "[Download] 下载完成: %s (%s) -> %s\n",
            item->filename.c_str(), format_bytes(item->total_bytes).c_str(), item->destination_path.c_str());
        std::fflush(stdout);
        update_status_text((std::string(tr_full("下载完成: ", "下載完成: ", "Download finished: ")) + item->filename).c_str(), TRUE);
        if (item->wk_download) {
            g_object_unref(item->wk_download);
            item->wk_download = nullptr;
        }
        active_cli_downloads.erase(
            std::remove(active_cli_downloads.begin(), active_cli_downloads.end(), item),
            active_cli_downloads.end()
        );
    }), fin_holder, +[](gpointer data, GClosure*) {
        delete static_cast<std::shared_ptr<DownloadCliItem>*>(data);
    }, (GConnectFlags)0);

    auto* fail_holder = new std::shared_ptr<DownloadCliItem>(item);
    g_signal_connect_data(download, "failed", G_CALLBACK(+[](WebKitDownload*, GError* error, gpointer data) {
        auto* sp = static_cast<std::shared_ptr<DownloadCliItem>*>(data);
        auto item = *sp;
        if (error && g_error_matches(error, WEBKIT_DOWNLOAD_ERROR, WEBKIT_DOWNLOAD_ERROR_CANCELLED_BY_USER)) {
            std::fprintf(stdout, "[Download] 已取消下载: %s\n", item->filename.c_str());
            update_status_text((std::string(tr_full("已取消下载: ", "已取消下載: ", "Download cancelled: ")) + item->filename).c_str(), TRUE);
        } else {
            std::fprintf(stdout, "[Download] 下载失败: %s (%s)\n", item->filename.c_str(), error && error->message ? error->message : "unknown");
            update_status_text((std::string(tr_full("下载失败: ", "下載失敗: ", "Download failed: ")) + item->filename).c_str(), TRUE);
        }
        std::fflush(stdout);
        if (item->wk_download) {
            g_object_unref(item->wk_download);
            item->wk_download = nullptr;
        }
        active_cli_downloads.erase(
            std::remove(active_cli_downloads.begin(), active_cli_downloads.end(), item),
            active_cli_downloads.end()
        );
    }), fail_holder, +[](gpointer data, GClosure*) {
        delete static_cast<std::shared_ptr<DownloadCliItem>*>(data);
    }, (GConnectFlags)0);
}

void refresh_history_ui() {
    if (!history_store) return;
    gtk_list_store_clear(history_store);
    for (int i = (int)history_list.size() - 1; i >= 0; --i) {
        GtkTreeIter iter;
        gtk_list_store_append(history_store, &iter);
        gtk_list_store_set(history_store, &iter, REC_TEXT, history_list[i].title.c_str(),
            REC_URL, history_list[i].url.c_str(), REC_TIME, history_list[i].time.c_str(),
            REC_SELECTED, FALSE, REC_INDEX, i, -1);
    }
}

void refresh_bookmark_ui() {
    if (!bookmark_store) return;
    gtk_list_store_clear(bookmark_store);
    for (int i = (int)bookmark_list.size() - 1; i >= 0; --i) {
        GtkTreeIter iter;
        gtk_list_store_append(bookmark_store, &iter);
        gtk_list_store_set(bookmark_store, &iter, REC_TEXT, bookmark_list[i].title.c_str(),
            REC_URL, bookmark_list[i].url.c_str(), REC_TIME, bookmark_list[i].time.c_str(),
            REC_SELECTED, FALSE, REC_INDEX, i, -1);
    }
}

static void rebuild_record_popover_list(GtkWidget* listbox, GtkWidget* popover,
                                        const std::vector<RecordItem>& items,
                                        IconType icon_type, const char* empty_text, int max_items) {
    if (!listbox || !GTK_IS_LIST_BOX(listbox)) return;
    GList* children = gtk_container_get_children(GTK_CONTAINER(listbox));
    for (GList* l = children; l != nullptr; l = l->next) {
        gtk_widget_destroy(GTK_WIDGET(l->data));
    }
    g_list_free(children);

    if (items.empty()) {
        GtkWidget* empty_row = gtk_list_box_row_new();
        gtk_list_box_row_set_activatable(GTK_LIST_BOX_ROW(empty_row), FALSE);
        gtk_list_box_row_set_selectable(GTK_LIST_BOX_ROW(empty_row), FALSE);
        GtkWidget* lbl = gtk_label_new(empty_text);
        gtk_container_set_border_width(GTK_CONTAINER(lbl), 18);
        gtk_container_add(GTK_CONTAINER(empty_row), lbl);
        gtk_widget_show_all(empty_row);
        gtk_list_box_insert(GTK_LIST_BOX(listbox), empty_row, -1);
        return;
    }

    int count = 0;
    for (int i = (int)items.size() - 1; i >= 0 && (max_items < 0 || count < max_items); --i, ++count) {
        const auto& item = items[i];
        GtkWidget* row = gtk_list_box_row_new();
        gtk_list_box_row_set_activatable(GTK_LIST_BOX_ROW(row), FALSE);
        gtk_list_box_row_set_selectable(GTK_LIST_BOX_ROW(row), FALSE);

        GtkWidget* btn = gtk_button_new();
        gtk_button_set_relief(GTK_BUTTON(btn), GTK_RELIEF_NONE);
        gtk_widget_set_can_focus(btn, FALSE);
        gtk_style_context_add_class(gtk_widget_get_style_context(btn), "flat");
        gtk_widget_set_tooltip_text(btn, item.url.c_str());

        GtkWidget* hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
        gtk_box_pack_start(GTK_BOX(hbox), create_vector_icon(icon_type, 14), FALSE, FALSE, 0);
        std::string label_text = item.title.empty() ? item.url : item.title;
        GtkWidget* lbl = gtk_label_new(label_text.c_str());
        gtk_label_set_xalign(GTK_LABEL(lbl), 0.0f);
        gtk_label_set_ellipsize(GTK_LABEL(lbl), PANGO_ELLIPSIZE_END);
        gtk_label_set_max_width_chars(GTK_LABEL(lbl), 32);
        gtk_box_pack_start(GTK_BOX(hbox), lbl, TRUE, TRUE, 0);
        gtk_container_add(GTK_CONTAINER(btn), hbox);

        struct PopClickCtx { GtkWidget* pop; std::string url; };
        auto* ctx = new PopClickCtx{popover, item.url};
        g_signal_connect_data(btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
            auto* c = static_cast<PopClickCtx*>(data);
            if (c->pop) gtk_widget_hide(c->pop);
            if (!c->url.empty()) navigate_in_current_or_new_tab(c->url.c_str());
        }), ctx, +[](gpointer data, GClosure*) {
            delete static_cast<PopClickCtx*>(data);
        }, (GConnectFlags)0);

        gtk_container_add(GTK_CONTAINER(row), btn);
        gtk_widget_show_all(row);
        gtk_list_box_insert(GTK_LIST_BOX(listbox), row, -1);
    }
}

void rebuild_bookmark_popover_ui() {
    rebuild_record_popover_list(bm_popover_listbox, bm_popover, bookmark_list,
        ICON_STAR_FILLED, tr_full("暂无书签", "暫無書籤", "No bookmarks yet"), -1);
}

struct SniffedResource {
    std::string url;
    std::string mime;
    std::string category; // "video", "audio", "stream", "image", "other"
    guint64 size = 0;
};

static std::vector<SniffedResource>* get_webview_sniffed_list(WebKitWebView* view, bool create_if_missing) {
    if (!view || !WEBKIT_IS_WEB_VIEW(view)) return nullptr;
    auto* list = static_cast<std::vector<SniffedResource>*>(g_object_get_data(G_OBJECT(view), "wb_sniffed_resources"));
    if (!list && create_if_missing) {
        list = new std::vector<SniffedResource>();
        g_object_set_data_full(G_OBJECT(view), "wb_sniffed_resources", list, [](gpointer p) {
            delete static_cast<std::vector<SniffedResource>*>(p);
        });
    }
    return list;
}

static void clear_webview_sniffed_list(WebKitWebView* view) {
    auto* list = get_webview_sniffed_list(view, false);
    if (list) list->clear();
}

static std::string classify_sniffed_resource(const std::string& url, const std::string& raw_mime) {
    std::string m = to_lower_ascii(raw_mime);
    size_t semi = m.find(';');
    if (semi != std::string::npos) m = m.substr(0, semi);
    m = trim_whitespace(m);

    std::string clean_url = to_lower_ascii(url);
    size_t q = clean_url.find_first_of("?#");
    if (q != std::string::npos) clean_url = clean_url.substr(0, q);

    auto ends_with = [&](const std::string& suf) -> bool {
        return clean_url.size() >= suf.size() &&
               clean_url.compare(clean_url.size() - suf.size(), suf.size(), suf) == 0;
    };

    if (m == "application/vnd.apple.mpegurl" || m == "application/x-mpegurl" ||
        m == "application/dash+xml" || ends_with(".m3u8") || ends_with(".mpd")) {
        return "stream";
    }
    if (m.rfind("video/", 0) == 0 || ends_with(".mp4") || ends_with(".webm") ||
        ends_with(".mkv") || ends_with(".mov") || ends_with(".flv") ||
        ends_with(".avi") || ends_with(".ts") || ends_with(".m4s") || ends_with(".m4v")) {
        return "video";
    }
    if (m.rfind("audio/", 0) == 0 || ends_with(".mp3") || ends_with(".m4a") ||
        ends_with(".aac") || ends_with(".ogg") || ends_with(".wav") || ends_with(".flac")) {
        return "audio";
    }
    if (m.rfind("image/", 0) == 0 || has_image_extension(clean_url)) {
        return "image";
    }
    if (m == "application/pdf" || m == "application/zip" ||
        ends_with(".pdf") || ends_with(".zip") || ends_with(".apk")) {
        return "other";
    }
    if ((m == "application/octet-stream" || ends_with(".m4s") || ends_with(".ts") || ends_with(".key"))) {
        return "stream";
    }
    return "";
}

static void record_sniffed_resource(WebKitWebView* view, const std::string& url, const std::string& mime, guint64 size) {
    if (!resource_sniffer_enabled || !view || !WEBKIT_IS_WEB_VIEW(view) || url.empty()) return;
    if (url.rfind("about:", 0) == 0 || url.rfind("javascript:", 0) == 0 || url.rfind("data:", 0) == 0) return;

    std::string cat = classify_sniffed_resource(url, mime);
    if (cat.empty()) return;

    auto* list = get_webview_sniffed_list(view, true);
    if (!list) return;
    for (auto& existing : *list) {
        if (existing.url == url) {
            if (existing.mime.empty() && !mime.empty()) existing.mime = mime;
            if (existing.size == 0 && size > 0) existing.size = size;
            return;
        }
    }
    if (list->size() >= 500) return;
    SniffedResource item;
    item.url = url;
    item.mime = mime;
    item.category = cat;
    item.size = size;
    list->push_back(item);
}

struct SniffResourceCtx {
    WebKitWebView* view;
    gboolean view_alive;
};

static void on_sniff_view_weak_notify(gpointer data, GObject*) {
    auto* ctx = static_cast<SniffResourceCtx*>(data);
    if (ctx) {
        ctx->view_alive = FALSE;
        ctx->view = nullptr;
    }
}

static void on_sniff_ctx_destroy(gpointer data, GClosure*) {
    auto* ctx = static_cast<SniffResourceCtx*>(data);
    if (!ctx) return;
    if (ctx->view_alive && ctx->view) {
        g_object_weak_unref(G_OBJECT(ctx->view), on_sniff_view_weak_notify, ctx);
    }
    delete ctx;
}

static void on_sniff_resource_response(WebKitWebResource* resource, GParamSpec*, gpointer data) {
    auto* ctx = static_cast<SniffResourceCtx*>(data);
    if (!ctx || !ctx->view_alive || !ctx->view || !WEBKIT_IS_WEB_VIEW(ctx->view)) return;
    if (!resource_sniffer_enabled || !resource || !WEBKIT_IS_WEB_RESOURCE(resource)) return;

    WebKitURIResponse* resp = webkit_web_resource_get_response(resource);
    if (!resp) return;
    const gchar* uri = webkit_web_resource_get_uri(resource);
    if (!uri || !*uri) uri = webkit_uri_response_get_uri(resp);
    if (!uri || !*uri) return;

    const gchar* mime = webkit_uri_response_get_mime_type(resp);
    guint64 size = webkit_uri_response_get_content_length(resp);
    record_sniffed_resource(ctx->view, uri, mime ? mime : "", size);
}

static void on_webview_resource_load_started(WebKitWebView* view, WebKitWebResource* resource, WebKitURIRequest* request, gpointer) {
    if (!resource_sniffer_enabled || !view || !resource) return;
    const gchar* uri = webkit_web_resource_get_uri(resource);
    if ((!uri || !*uri) && request) uri = webkit_uri_request_get_uri(request);
    if (uri && *uri) {
        record_sniffed_resource(view, uri, "", 0);
    }
    auto* ctx = new SniffResourceCtx{view, TRUE};
    g_object_weak_ref(G_OBJECT(view), on_sniff_view_weak_notify, ctx);
    g_signal_connect_data(resource, "notify::response",
        G_CALLBACK(on_sniff_resource_response), ctx, on_sniff_ctx_destroy, (GConnectFlags)0);
}

static void apply_sniffer_user_scripts() {
    if (!user_content_manager) return;
    webkit_user_content_manager_remove_all_scripts(user_content_manager);

    const char* load_hook_js =
        "window.addEventListener('load', function() {"
        "  try { window.webkit.messageHandlers.wb_page_loaded.postMessage(location.href); } catch(e) {}"
        "}, { once: true });";
    WebKitUserScript* load_script = webkit_user_script_new(
        load_hook_js,
        WEBKIT_USER_CONTENT_INJECT_TOP_FRAME,
        WEBKIT_USER_SCRIPT_INJECT_AT_DOCUMENT_END,
        NULL, NULL);
    webkit_user_content_manager_add_script(user_content_manager, load_script);
    webkit_user_script_unref(load_script);

    if (resource_sniffer_enabled) {
        const char* high_hook_js = R"JS((() => {
          if (window.__wbHighSniffHooked) return;
          window.__wbHighSniffHooked = true;
          const mediaRe = /\.(m3u8|mpd|mp4|webm|flv|mkv|mov|ts|m4s|mp3|m4a|aac|ogg|wav)(\?|$)/i;
          const report = (u, kind) => {
            try {
              if (!u || typeof u !== 'string') return;
              if (u.startsWith('data:') || u.startsWith('javascript:') || u.startsWith('about:')) return;
              if (u.startsWith('blob:') || mediaRe.test(u)) {
                if (window.webkit && window.webkit.messageHandlers && window.webkit.messageHandlers.wb_sniffed_resources) {
                  window.webkit.messageHandlers.wb_sniffed_resources.postMessage(JSON.stringify({
                    pageUrl: location.href,
                    items: [{url: u, kind: kind || 'video/'}]
                  }));
                }
              }
            } catch (e) {}
          };
          if (window.fetch) {
            const origFetch = window.fetch;
            window.fetch = function(input, init) {
              try {
                const u = typeof input === 'string' ? input : (input && input.url ? input.url : '');
                report(u, 'video/');
              } catch (e) {}
              return origFetch.apply(this, arguments);
            };
          }
          if (window.XMLHttpRequest && window.XMLHttpRequest.prototype.open) {
            const origOpen = window.XMLHttpRequest.prototype.open;
            window.XMLHttpRequest.prototype.open = function(method, url) {
              try { report(String(url || ''), 'video/'); } catch (e) {}
              return origOpen.apply(this, arguments);
            };
          }
          if (window.URL && window.URL.createObjectURL) {
            const origCreate = window.URL.createObjectURL;
            window.URL.createObjectURL = function(obj) {
              const res = origCreate.apply(this, arguments);
              try {
                const t = (obj && obj.type) ? obj.type : 'video/';
                report(res, t);
              } catch (e) {}
              return res;
            };
          }
        })();)JS";
        WebKitUserScript* hook_script = webkit_user_script_new(
            high_hook_js,
            WEBKIT_USER_CONTENT_INJECT_ALL_FRAMES,
            WEBKIT_USER_SCRIPT_INJECT_AT_DOCUMENT_START,
            NULL, NULL);
        webkit_user_content_manager_add_script(user_content_manager, hook_script);
        webkit_user_script_unref(hook_script);
    }
}

static void run_dom_sniffer_script(WebKitWebView* view) {
    if (!resource_sniffer_enabled || !view || !WEBKIT_IS_WEB_VIEW(view)) return;
    const char* js = R"JS((() => { try {
        const seen = new Set();
        const items = [];
        const pushItem = (u, kind) => {
          if (!u || typeof u !== 'string') return;
          if (u.startsWith('data:') || u.startsWith('javascript:') || u.startsWith('about:')) return;
          if (seen.has(u)) return;
          seen.add(u);
          items.push({url: u, kind: kind});
        };
        const extractCssUrls = (cssVal, kind) => {
          if (!cssVal || cssVal === 'none') return;
          const re = /url\(\s*['"]?([^'")]+)['"]?\s*\)/gi;
          let m;
          while ((m = re.exec(cssVal)) !== null) {
            if (m[1]) pushItem(m[1], kind);
          }
        };

        try {
          if (window.performance && performance.getEntriesByType) {
            performance.getEntriesByType('resource').forEach(entry => {
              if (entry && entry.name) {
                let k = '';
                if (entry.initiatorType === 'video') k = 'video/';
                else if (entry.initiatorType === 'audio') k = 'audio/';
                else if (entry.initiatorType === 'img') k = 'image/';
                pushItem(entry.name, k);
              }
            });
          }
        } catch (e) {}
        const scanDoc = (doc) => {
          if (!doc) return;
          doc.querySelectorAll('video, audio').forEach(el => {
            const kind = el.tagName.toLowerCase() === 'audio' ? 'audio/' : 'video/';
            if (el.currentSrc) pushItem(el.currentSrc, kind);
            if (el.src) pushItem(el.src, kind);
            if (el.poster) pushItem(el.poster, 'image/');
            el.querySelectorAll('source').forEach(s => { if (s.src) pushItem(s.src, kind); });
          });
          doc.querySelectorAll('img').forEach(img => {
            const u = img.currentSrc || img.src;
            if (u) pushItem(u, 'image/');
          });
          doc.querySelectorAll('picture source, link[rel="preload"]').forEach(el => {
            if (el.src) pushItem(el.src, 'image/');
            if (el.href) pushItem(el.href, 'other');
            if (el.srcset) {
              el.srcset.split(',').forEach(part => {
                const u = part.trim().split(/\s+/)[0];
                if (u) pushItem(u, 'image/');
              });
            }
          });
          doc.querySelectorAll('iframe').forEach(fr => {
            try { if (fr.contentDocument) scanDoc(fr.contentDocument); } catch (e) {}
          });
          {
            try {
              const html = doc.documentElement ? doc.documentElement.innerHTML : '';
              const urlRe = /https?:\\?\/\\?\/[^\s"'<>\\]+\.(m3u8|mpd|mp4|webm|flv|mp3|m4a)(\?[^\s"'<>\\]*)?/gi;
              let m;
              let limit = 0;
              while ((m = urlRe.exec(html)) !== null && limit < 60) {
                pushItem(m[0].replace(/\\\//g, '/'), 'video/');
                limit++;
              }
            } catch (e) {}
            doc.querySelectorAll('svg image').forEach(si => {
              const href = si.getAttribute('href') || si.getAttribute('xlink:href');
              if (href) pushItem(href, 'image/');
            });
            const scanStyleObj = (st) => {
              if (!st) return;
              [st.backgroundImage, st.maskImage, st.webkitMaskImage, st.borderImageSource, st.listStyleImage, st.content].forEach(val => {
                if (val && val.includes('url(')) extractCssUrls(val, 'image/');
              });
            };
            const allEls = doc.querySelectorAll('*');
            for (let idx = 0; idx < allEls.length && items.length < 450; ++idx) {
              const el = allEls[idx];
              try {
                scanStyleObj(getComputedStyle(el));
                scanStyleObj(getComputedStyle(el, '::before'));
                scanStyleObj(getComputedStyle(el, '::after'));
                const inlineStyle = el.getAttribute && el.getAttribute('style');
                if (inlineStyle && inlineStyle.includes('url(')) extractCssUrls(inlineStyle, 'image/');
                if (el.shadowRoot) scanDoc(el.shadowRoot);
              } catch (e) {}
            }
          }
        };
        scanDoc(document);
        if (items.length > 0 && window.webkit && window.webkit.messageHandlers && window.webkit.messageHandlers.wb_sniffed_resources) {
          window.webkit.messageHandlers.wb_sniffed_resources.postMessage(JSON.stringify({
            pageUrl: location.href,
            items: items.slice(0, 450)
          }));
        }
      } catch (e) {}
    })();)JS";
    webkit_web_view_evaluate_javascript(view, js, -1, nullptr, nullptr, nullptr, context_menu_run_js_finished, nullptr);
}

void rebuild_sniffer_popover_ui() {
    if (!sniffer_popover_listbox || !GTK_IS_LIST_BOX(sniffer_popover_listbox)) return;
    GList* children = gtk_container_get_children(GTK_CONTAINER(sniffer_popover_listbox));
    for (GList* l = children; l != nullptr; l = l->next) {
        gtk_widget_destroy(GTK_WIDGET(l->data));
    }
    g_list_free(children);

    GtkWidget* cur_wv = get_current_webview();
    auto* list = cur_wv ? get_webview_sniffed_list(WEBKIT_WEB_VIEW(cur_wv), false) : nullptr;
    if (!list || list->empty()) {
        GtkWidget* empty_row = gtk_list_box_row_new();
        gtk_list_box_row_set_activatable(GTK_LIST_BOX_ROW(empty_row), FALSE);
        gtk_list_box_row_set_selectable(GTK_LIST_BOX_ROW(empty_row), FALSE);
        GtkWidget* lbl = gtk_label_new(tr_full("当前页面暂未嗅探到媒体资源", "目前頁面暫未嗅探到媒體資源", "No media resources detected on this page"));
        gtk_container_set_border_width(GTK_CONTAINER(lbl), 18);
        gtk_container_add(GTK_CONTAINER(empty_row), lbl);
        gtk_widget_show_all(empty_row);
        gtk_list_box_insert(GTK_LIST_BOX(sniffer_popover_listbox), empty_row, -1);
        return;
    }

    for (int i = (int)list->size() - 1; i >= 0; --i) {
        const auto& res = (*list)[i];
        GtkWidget* row = gtk_list_box_row_new();
        gtk_list_box_row_set_activatable(GTK_LIST_BOX_ROW(row), FALSE);
        gtk_list_box_row_set_selectable(GTK_LIST_BOX_ROW(row), FALSE);

        GtkWidget* hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
        gtk_container_set_border_width(GTK_CONTAINER(hbox), 4);

        const char* tag = tr_full("[资源]", "[資源]", "[Res]");
        if (res.category == "video") tag = tr_full("[视频]", "[影片]", "[Video]");
        else if (res.category == "audio") tag = tr_full("[音频]", "[音訊]", "[Audio]");
        else if (res.category == "stream") tag = tr_full("[流媒体]", "[串流]", "[Stream]");
        else if (res.category == "image") tag = tr_full("[图片]", "[圖片]", "[Image]");

        std::string fname = extract_filename_from_url(res.url);
        if (fname.empty()) fname = res.url;
        std::string meta = std::string(tag) + " " + fname;
        if (!res.mime.empty() || res.size > 0) {
            meta += " (";
            if (!res.mime.empty()) meta += res.mime;
            if (res.size > 0) {
                if (!res.mime.empty()) meta += ", ";
                meta += format_bytes(res.size);
            }
            meta += ")";
        }

        GtkWidget* lbl = gtk_label_new(meta.c_str());
        gtk_label_set_xalign(GTK_LABEL(lbl), 0.0f);
        gtk_label_set_ellipsize(GTK_LABEL(lbl), PANGO_ELLIPSIZE_END);
        gtk_label_set_max_width_chars(GTK_LABEL(lbl), 28);
        gtk_widget_set_tooltip_text(lbl, res.url.c_str());
        gtk_box_pack_start(GTK_BOX(hbox), lbl, TRUE, TRUE, 0);

        GtkWidget* dl_btn = gtk_button_new();
        gtk_container_add(GTK_CONTAINER(dl_btn), create_vector_icon(ICON_DOWNLOAD, 14));
        gtk_button_set_relief(GTK_BUTTON(dl_btn), GTK_RELIEF_NONE);
        gtk_widget_set_can_focus(dl_btn, FALSE);
        gtk_style_context_add_class(gtk_widget_get_style_context(dl_btn), "flat");
        gtk_widget_set_tooltip_text(dl_btn, tr_full("下载此资源", "下載此資源", "Download resource"));

        std::string* dl_url_copy = new std::string(res.url);
        g_signal_connect_data(dl_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
            std::string* u = static_cast<std::string*>(data);
            if (sniffer_popover) gtk_widget_hide(sniffer_popover);
            if (!u || u->empty()) return;
            GtkWidget* wv = get_current_webview();
            if (!wv) return;
            if (u->rfind("blob:", 0) == 0) {
                std::string js =
                    "(()=>{"
                    "fetch(\"" + json_escape_str(*u) + "\").then(r=>r.blob()).then(b=>{"
                    "const fr=new FileReader();"
                    "fr.onloadend=()=>{try{window.webkit.messageHandlers.wb_save_data_url.postMessage(String(fr.result||''));}catch(e){}};"
                    "fr.readAsDataURL(b);"
                    "}).catch(()=>{});"
                    "})();";
                webkit_web_view_evaluate_javascript(WEBKIT_WEB_VIEW(wv), js.c_str(), -1,
                    nullptr, nullptr, nullptr, context_menu_run_js_finished, nullptr);
            } else {
                WebKitDownload* dl = webkit_web_view_download_uri(WEBKIT_WEB_VIEW(wv), u->c_str());
                if (dl) g_object_unref(dl);
            }
        }), dl_url_copy, +[](gpointer data, GClosure*) {
            delete static_cast<std::string*>(data);
        }, (GConnectFlags)0);
        gtk_box_pack_start(GTK_BOX(hbox), dl_btn, FALSE, FALSE, 0);

        GtkWidget* cp_btn = gtk_button_new();
        gtk_container_add(GTK_CONTAINER(cp_btn), create_vector_icon(ICON_COPY, 14));
        gtk_button_set_relief(GTK_BUTTON(cp_btn), GTK_RELIEF_NONE);
        gtk_widget_set_can_focus(cp_btn, FALSE);
        gtk_style_context_add_class(gtk_widget_get_style_context(cp_btn), "flat");
        std::string* cp_url_copy = new std::string(res.url);
        g_signal_connect_data(cp_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
            std::string* u = static_cast<std::string*>(data);
            if (u && !u->empty()) {
                GtkClipboard* cb = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
                gtk_clipboard_set_text(cb, u->c_str(), (gint)u->size());
                update_status_text(tr_full("已复制资源地址", "已複製資源位址", "Resource URL copied"), TRUE);
            }
        }), cp_url_copy, +[](gpointer data, GClosure*) {
            delete static_cast<std::string*>(data);
        }, (GConnectFlags)0);
        gtk_box_pack_start(GTK_BOX(hbox), cp_btn, FALSE, FALSE, 0);

        GtkWidget* view_btn = gtk_button_new();
        gtk_container_add(GTK_CONTAINER(view_btn), create_vector_icon(ICON_GLOBE, 14));
        gtk_button_set_relief(GTK_BUTTON(view_btn), GTK_RELIEF_NONE);
        gtk_widget_set_can_focus(view_btn, FALSE);
        gtk_style_context_add_class(gtk_widget_get_style_context(view_btn), "flat");
        std::string* view_url_copy = new std::string(res.url);
        g_signal_connect_data(view_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
            std::string* u = static_cast<std::string*>(data);
            if (sniffer_popover) gtk_widget_hide(sniffer_popover);
            if (u && !u->empty()) add_tab(u->c_str());
        }), view_url_copy, +[](gpointer data, GClosure*) {
            delete static_cast<std::string*>(data);
        }, (GConnectFlags)0);
        gtk_box_pack_start(GTK_BOX(hbox), view_btn, FALSE, FALSE, 0);

        gtk_container_add(GTK_CONTAINER(row), hbox);
        gtk_widget_show_all(row);
        gtk_list_box_insert(GTK_LIST_BOX(sniffer_popover_listbox), row, -1);
    }
}

void rebuild_history_popover_ui() {
    rebuild_record_popover_list(hist_popover_listbox, hist_popover, history_list,
        ICON_HISTORY, tr_full("暂无历史记录", "暫無歷史記錄", "No history yet"), 100);
}

void on_record_toggle(GtkCellRendererToggle* renderer, gchar* path_str, gpointer data) {
    GtkTreeModel* model = GTK_TREE_MODEL(data);
    GtkTreePath* path = gtk_tree_path_new_from_string(path_str);
    GtkTreeIter iter;
    if (gtk_tree_model_get_iter(model, &iter, path)) {
        gboolean selected = FALSE;
        const int selected_col = REC_SELECTED;
        gtk_tree_model_get(model, &iter, selected_col, &selected, -1);
        gtk_list_store_set(GTK_LIST_STORE(model), &iter, selected_col, !selected, -1);
    }
    gtk_tree_path_free(path);
}

void open_record_row_url(GtkTreeModel* model, GtkTreeIter* iter) {
    if (!model || !iter) return;
    gchar* url = nullptr;
    gtk_tree_model_get(model, iter, REC_URL, &url, -1);
    if (url && *url) {
        add_tab(url);
    }
    g_free(url);
}

void on_record_row_activated(GtkTreeView* tree, GtkTreePath* path, GtkTreeViewColumn*, gpointer) {
    GtkTreeModel* model = gtk_tree_view_get_model(tree);
    GtkTreeIter iter;
    if (model && path && gtk_tree_model_get_iter(model, &iter, path)) {
        open_record_row_url(model, &iter);
    }
}

GtkWidget* create_record_tree(GtkListStore* store,
                               const char* col1_title = nullptr,
                               const char* col2_title = nullptr,
                               const char* col3_title = nullptr,
                               GCallback row_activated_cb = G_CALLBACK(on_record_row_activated)) {
    GtkWidget* tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));

    {
        GtkCellRenderer* toggle = gtk_cell_renderer_toggle_new();
        GtkTreeViewColumn* select_col = gtk_tree_view_column_new_with_attributes(
            tr_full("选择", "選擇", "Select"), toggle, "active", REC_SELECTED, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(tree), select_col);
        record_selection_columns.push_back(select_col);
        g_signal_connect(toggle, "toggled", G_CALLBACK(on_record_toggle), store);
    }

    GtkCellRenderer* text = gtk_cell_renderer_text_new();
    g_object_set(text, "ellipsize", PANGO_ELLIPSIZE_END, "ellipsize-set", TRUE,
                 "width-chars", 20, "max-width-chars", 34, NULL);
    GtkTreeViewColumn* col = gtk_tree_view_column_new_with_attributes(
        col1_title ? col1_title : tr_full("网页标题", "網頁標題", "Page title"), text, "text", REC_TEXT, NULL);
    gtk_tree_view_column_set_expand(col, TRUE);
    gtk_tree_view_column_set_resizable(col, TRUE);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), col);

    text = gtk_cell_renderer_text_new();
    g_object_set(text, "ellipsize", PANGO_ELLIPSIZE_END, "ellipsize-set", TRUE,
                 "width-chars", 22, "max-width-chars", 38, NULL);
    col = gtk_tree_view_column_new_with_attributes(
        col2_title ? col2_title : tr_full("网址", "網址", "Address"), text, "text", REC_URL, NULL);
    gtk_tree_view_column_set_expand(col, TRUE);
    gtk_tree_view_column_set_resizable(col, TRUE);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), col);

    text = gtk_cell_renderer_text_new();
    g_object_set(text, "ellipsize", PANGO_ELLIPSIZE_END, "ellipsize-set", TRUE,
                 "width-chars", 17, "max-width-chars", 22, NULL);
    col = gtk_tree_view_column_new_with_attributes(
        col3_title ? col3_title : tr_full("时间", "時間", "Time"), text, "text", REC_TIME, NULL);
    gtk_tree_view_column_set_resizable(col, TRUE);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), col);

    if (row_activated_cb) {
        g_signal_connect(tree, "row-activated", row_activated_cb, nullptr);
    }
    return tree;
}

void set_record_multi_mode(bool enabled) {
    record_multi_mode = enabled;
    if (record_multi_button) gtk_button_set_label(GTK_BUTTON(record_multi_button), enabled ? tr_full("退出多选", "退出多選", "Exit selection") : tr_full("多选", "多選", "Select"));
    if (record_select_all_button) gtk_widget_set_visible(record_select_all_button, enabled);
    if (record_invert_button) gtk_widget_set_visible(record_invert_button, enabled);
    if (record_delete_button) gtk_widget_set_visible(record_delete_button, enabled);
    if (record_copy_button) gtk_widget_set_visible(record_copy_button, enabled);
    for (GtkTreeViewColumn* column : record_selection_columns)
        gtk_tree_view_column_set_visible(column, enabled);
}

GtkListStore* current_pref_data_store() {
    if (pref_current_page == "history") return history_store;
    if (pref_current_page == "bookmarks") return bookmark_store;
    if (pref_current_page == "cookies") return cookie_store;
    if (pref_current_page == "permissions") return perm_store;
    return nullptr;
}

void on_record_multi(GtkWidget*, gpointer) { set_record_multi_mode(!record_multi_mode); }

void on_record_select_all(GtkWidget*, gpointer) {
    GtkListStore* store = current_pref_data_store();
    if (!store) return;
    GtkTreeIter iter;
    gboolean valid = gtk_tree_model_get_iter_first(GTK_TREE_MODEL(store), &iter);
    while (valid) {
        const int selected_col = REC_SELECTED;
        gtk_list_store_set(store, &iter, selected_col, TRUE, -1);
        valid = gtk_tree_model_iter_next(GTK_TREE_MODEL(store), &iter);
    }
}

void on_record_invert(GtkWidget*, gpointer) {
    GtkListStore* store = current_pref_data_store();
    if (!store) return;
    GtkTreeIter iter;
    gboolean valid = gtk_tree_model_get_iter_first(GTK_TREE_MODEL(store), &iter);
    while (valid) {
        gboolean selected = FALSE;
        const int selected_col = REC_SELECTED;
        gtk_tree_model_get(GTK_TREE_MODEL(store), &iter, selected_col, &selected, -1);
        gtk_list_store_set(GTK_LIST_STORE(store), &iter, selected_col, !selected, -1);
        valid = gtk_tree_model_iter_next(GTK_TREE_MODEL(store), &iter);
    }
}

void on_record_copy_selected(GtkWidget*, gpointer) {
    GtkListStore* store = current_pref_data_store();
    if (!store) return;
    std::string copied;
    GtkTreeIter iter;
    gboolean valid = gtk_tree_model_get_iter_first(GTK_TREE_MODEL(store), &iter);
    while (valid) {
        gboolean selected = FALSE;
        gtk_tree_model_get(GTK_TREE_MODEL(store), &iter, REC_SELECTED, &selected, -1);
        if (selected) {
            gchar *a = nullptr, *b = nullptr, *c = nullptr;
            gtk_tree_model_get(GTK_TREE_MODEL(store), &iter, REC_TEXT, &a, REC_URL, &b, REC_TIME, &c, -1);
            copied += (a ? a : "") + std::string("\t") + (b ? b : "") + "\t" + (c ? c : "") + "\n";
            g_free(a); g_free(b); g_free(c);
        }
        valid = gtk_tree_model_iter_next(GTK_TREE_MODEL(store), &iter);
    }
    if (copied.empty()) {
        update_status_text(tr_full("请先勾选要复制的项目", "請先勾選要複製的項目", "Select items to copy first"), TRUE);
        return;
    }
    GtkClipboard* clipboard = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
    gtk_clipboard_set_text(clipboard, copied.c_str(), (gint)copied.size());
    update_status_text(tr_full("已复制选中内容", "已複製選中內容", "Selected items copied"), TRUE);
}

void refresh_cookies_from_manager();
void save_permissions();
void refresh_permission_ui();

void on_record_delete_selected(GtkWidget*, gpointer) {
    GtkListStore* store = current_pref_data_store();
    if (!store) return;
    std::vector<int> indices;
    GtkTreeIter iter;
    gboolean valid = gtk_tree_model_get_iter_first(GTK_TREE_MODEL(store), &iter);
    while (valid) {
        gboolean selected = FALSE;
        gint index = -1;
        gtk_tree_model_get(GTK_TREE_MODEL(store), &iter,
            REC_SELECTED, &selected,
            REC_INDEX, &index, -1);
        if (selected && index >= 0) indices.push_back(index);
        valid = gtk_tree_model_iter_next(GTK_TREE_MODEL(store), &iter);
    }
    if (indices.empty()) {
        update_status_text(tr_full("请先勾选要删除的项目", "請先勾選要刪除的項目", "Select items to delete first"), TRUE);
        return;
    }
    std::sort(indices.rbegin(), indices.rend());
    if (pref_current_page == "history") {
        for (int index : indices) {
            if (index < (int)history_list.size()) history_list.erase(history_list.begin() + index);
        }
        write_records(history_file, history_list);
        refresh_history_ui();
    } else if (pref_current_page == "bookmarks") {
        for (int index : indices) {
            if (index < (int)bookmark_list.size()) bookmark_list.erase(bookmark_list.begin() + index);
        }
        write_records(bookmark_file, bookmark_list);
        refresh_all_home_tabs();
        refresh_bookmark_ui();
        update_navigation_state();
    } else if (pref_current_page == "cookies") {
        for (int index : indices) {
            if (index >= 0 && index < (int)cached_cookies.size() && cached_cookies[index] && cookie_manager) {
                webkit_cookie_manager_delete_cookie(cookie_manager, cached_cookies[index], NULL, NULL, NULL);
            }
        }
        refresh_cookies_from_manager();
        update_status_text(tr_full("已删除选中 Cookies", "已刪除選中 Cookies", "Selected cookies deleted"), TRUE);
    } else if (pref_current_page == "permissions") {
        for (int index : indices) {
            if (index < (int)permission_list.size()) permission_list.erase(permission_list.begin() + index);
        }
        save_permissions();
        refresh_permission_ui();
        update_status_text(tr_full("已删除选中权限记录", "已刪除選中權限記錄", "Selected permissions deleted"), TRUE);
    }
}

static void clear_cached_cookies() {
    for (SoupCookie* c : cached_cookies) {
        if (c) soup_cookie_free(c);
    }
    cached_cookies.clear();
}

void on_cookies_fetched(GObject* source_object, GAsyncResult* res, gpointer user_data) {
    GError* error = nullptr;
    GList* cookies = webkit_cookie_manager_get_all_cookies_finish(WEBKIT_COOKIE_MANAGER(source_object), res, &error);
    if (error) {
        g_error_free(error);
        if (cookies) g_list_free_full(cookies, (GDestroyNotify)soup_cookie_free);
        return;
    }
    if (!cookie_store || !GTK_IS_LIST_STORE(cookie_store)) {
        if (cookies) g_list_free_full(cookies, (GDestroyNotify)soup_cookie_free);
        return;
    }
    gtk_list_store_clear(cookie_store);
    clear_cached_cookies();
    if (cookies) {
        for (GList* l = cookies; l != nullptr; l = l->next) {
            SoupCookie* cookie = (SoupCookie*)l->data;
            const gchar* domain = soup_cookie_get_domain(cookie);
            const gchar* name = soup_cookie_get_name(cookie);
            const gchar* cpath = soup_cookie_get_path(cookie);
            const gchar* cval = soup_cookie_get_value(cookie);
            std::string detail = std::string(cpath ? cpath : "/") + " | " + (cval ? cval : "");
            int idx = (int)cached_cookies.size();
            cached_cookies.push_back(soup_cookie_copy(cookie));
            GtkTreeIter iter;
            gtk_list_store_append(cookie_store, &iter);
            gtk_list_store_set(cookie_store, &iter,
                REC_TEXT, domain ? domain : "",
                REC_URL, name ? name : "",
                REC_TIME, detail.c_str(),
                REC_SELECTED, FALSE,
                REC_INDEX, idx, -1);
        }
        g_list_free_full(cookies, (GDestroyNotify)soup_cookie_free);
    }
}

void refresh_cookies_from_manager() {
    if (!cookie_manager) return;
    if (cookie_fetch_cancellable) {
        g_cancellable_cancel(cookie_fetch_cancellable);
        g_object_unref(cookie_fetch_cancellable);
    }
    cookie_fetch_cancellable = g_cancellable_new();
    webkit_cookie_manager_get_all_cookies(cookie_manager, cookie_fetch_cancellable, on_cookies_fetched, NULL);
}

void on_bookmark(GtkWidget* w, gpointer d) {
    GtkWidget* webview = get_current_webview();
    if (!webview) return;
    const gchar* uri = webkit_web_view_get_uri(WEBKIT_WEB_VIEW(webview));
    const gchar* title = webkit_web_view_get_title(WEBKIT_WEB_VIEW(webview));

    if (uri && *uri) {
        std::string t = (title && strlen(title) > 0) ? title : uri;
        t = sanitize_field(t);
        std::string time_buf = now_time_string();

        for (size_t i = 0; i < bookmark_list.size(); ++i) {
            if (bookmark_list[i].url == uri) {
                bookmark_list.erase(bookmark_list.begin() + i);
                write_records(bookmark_file, bookmark_list);
        refresh_all_home_tabs();
                refresh_bookmark_ui();
                update_navigation_state();
                update_status_text(tr_full("已取消收藏", "已取消收藏", "Bookmark removed"), TRUE);
                return;
            }
        }
        bookmark_list.push_back({time_buf, t, uri});
        write_records(bookmark_file, bookmark_list);
        refresh_all_home_tabs();
        refresh_bookmark_ui();
        update_navigation_state();
        update_status_text(tr_full("收藏成功", "收藏成功", "Bookmark added"), TRUE);
    }
}

void apply_page_zoom(GtkWidget* view);

const char* get_current_preferences_url() {
    if (pref_current_page == "home") return "about:preferences#home";
    if (pref_current_page == "history") return "about:history";
    if (pref_current_page == "bookmarks") return "about:bookmarks";
    if (pref_current_page == "cookies") return "about:cookies";
    if (pref_current_page == "permissions") return "about:permissions";
    if (pref_current_page == "about") return "about:about";
    return "about:preferences";
}

gboolean on_url_entry_focus_in(GtkWidget* widget, GdkEventFocus* event, gpointer user_data) {
    is_typing = TRUE;
    return FALSE;
}

gboolean on_url_entry_focus_out(GtkWidget* widget, GdkEventFocus* event, gpointer user_data) {
    is_typing = FALSE;
    GtkWidget* cur_page = get_current_page_widget();
    const char* ptype = get_page_type(cur_page);
    if (strcmp(ptype, "home") == 0) {
        if (url_entry && GTK_IS_ENTRY(url_entry)) gtk_entry_set_text(GTK_ENTRY(url_entry), "");
        return FALSE;
    }
    if (strcmp(ptype, "preferences") == 0) {
        if (url_entry && GTK_IS_ENTRY(url_entry)) gtk_entry_set_text(GTK_ENTRY(url_entry), get_current_preferences_url());
        return FALSE;
    }
    GtkWidget* webview = get_webview_from_page(cur_page);
    if (webview) {
        const gchar* uri = webkit_web_view_get_uri(WEBKIT_WEB_VIEW(webview));
        if (url_entry && GTK_IS_ENTRY(url_entry))
            gtk_entry_set_text(GTK_ENTRY(url_entry), uri ? uri : "");
        apply_page_zoom(webview);
    }
    return FALSE;
}

static void context_menu_run_js_finished(GObject* object, GAsyncResult* result, gpointer) {
    if (!object || !WEBKIT_IS_WEB_VIEW(object) || !result) return;
    GError* error = nullptr;
    JSCValue* js_value =
        webkit_web_view_evaluate_javascript_finish(WEBKIT_WEB_VIEW(object), result, &error);
    if (js_value) g_object_unref(js_value);
    if (error) g_error_free(error);
}

static std::string get_trimmed_entry_selection(GtkEditable* editable) {
    if (!editable || !GTK_IS_EDITABLE(editable)) return "";
    gint start_pos = 0, end_pos = 0;
    if (!gtk_editable_get_selection_bounds(editable, &start_pos, &end_pos) || start_pos == end_pos) {
        return "";
    }
    if (start_pos > end_pos) std::swap(start_pos, end_pos);
    gchar* selected = gtk_editable_get_chars(editable, start_pos, end_pos);
    std::string text(selected ? selected : "");
    g_free(selected);
    return trim_whitespace(text);
}

enum class ContextActionType {
    Cut,
    Copy,
    Paste,
    Delete,
    SelectAll,
    SearchSelected,
    OpenInNewTab,
    OpenInCurrentTab,
    DownloadUri,
    SaveImage,
    CopyUri,
    PageBack,
    PageForward,
    PageReloadOrStop,
    PageBookmark,
    PageSave,
    PageCopyUrl
};

struct UnifiedMenuItemData {
    GObject* target;
    bool is_entry;
    ContextActionType action;
    std::string uri_arg;
    gboolean target_alive;
};

static void on_unified_target_weak_notify(gpointer data, GObject*) {
    auto* item_data = static_cast<UnifiedMenuItemData*>(data);
    if (item_data) {
        item_data->target_alive = FALSE;
        item_data->target = nullptr;
    }
}

static void on_unified_menu_item_destroy(gpointer data, GClosure*) {
    auto* item_data = static_cast<UnifiedMenuItemData*>(data);
    if (!item_data) return;
    if (item_data->target_alive && item_data->target) {
        g_object_weak_unref(item_data->target, on_unified_target_weak_notify, item_data);
    }
    delete item_data;
}

static void on_unified_menu_item_activate(GtkMenuItem*, gpointer user_data) {
    auto* d = static_cast<UnifiedMenuItemData*>(user_data);
    if (!d || !d->target_alive || !d->target) return;

    if (d->is_entry) {
        if (!GTK_IS_ENTRY(d->target) || !GTK_IS_EDITABLE(d->target)) return;
        GtkEntry* entry = GTK_ENTRY(d->target);
        GtkEditable* editable = GTK_EDITABLE(entry);
        gint start_pos = 0, end_pos = 0;
        const gboolean has_sel = gtk_editable_get_selection_bounds(editable, &start_pos, &end_pos) && (start_pos != end_pos);

        switch (d->action) {
            case ContextActionType::Cut:
                if (has_sel) gtk_editable_cut_clipboard(editable);
                break;
            case ContextActionType::Copy:
                if (has_sel) gtk_editable_copy_clipboard(editable);
                break;
            case ContextActionType::Paste:
                gtk_editable_paste_clipboard(editable);
                break;
            case ContextActionType::Delete:
                if (has_sel) gtk_editable_delete_selection(editable);
                break;
            case ContextActionType::SelectAll:
                gtk_editable_select_region(editable, 0, -1);
                break;
            case ContextActionType::SearchSelected: {
                std::string selected_text = get_trimmed_entry_selection(editable);
                if (!selected_text.empty()) {
                    std::string target = get_search_url(selected_text);
                    if (target.empty()) {
                        is_typing = FALSE;
                        open_preferences_tab("search");
                        update_status_text(tr_full("请先添加搜索引擎", "請先新增搜尋引擎", "Please add a search engine first"), TRUE);
                        break;
                    }
                    GtkWidget* target_wv = get_current_webview();
                    if (target_wv && WEBKIT_IS_WEB_VIEW(target_wv)) {
                        is_typing = FALSE;
                        webkit_web_view_load_uri(WEBKIT_WEB_VIEW(target_wv), target.c_str());
                    } else {
                        add_tab(target.c_str());
                    }
                }
                break;
            }
            default:
                break;
        }
    } else {
        if (!WEBKIT_IS_WEB_VIEW(d->target)) return;
        WebKitWebView* webview = WEBKIT_WEB_VIEW(d->target);
        switch (d->action) {
            case ContextActionType::Cut:
                webkit_web_view_execute_editing_command(webview, "Cut");
                break;
            case ContextActionType::Copy:
                webkit_web_view_execute_editing_command(webview, "Copy");
                break;
            case ContextActionType::Paste:
                webkit_web_view_execute_editing_command(webview, "Paste");
                break;
            case ContextActionType::Delete:
                webkit_web_view_execute_editing_command(webview, "Delete");
                break;
            case ContextActionType::SelectAll:
                webkit_web_view_execute_editing_command(webview, "SelectAll");
                break;
            case ContextActionType::SearchSelected: {
                std::string prefix = get_search_url_prefix();
                if (prefix.empty()) {
                    open_preferences_tab("search");
                    update_status_text(tr_full("请先添加搜索引擎", "請先新增搜尋引擎", "Please add a search engine first"), TRUE);
                    break;
                }
                std::string script =
                    "(()=>{const s=String(window.getSelection()).trim();"
                    "if(s){const p='" + json_escape_str(prefix) + "';"
                    "location.href=p.includes('%s')?p.replace('%s',encodeURIComponent(s)):(p+encodeURIComponent(s));}})();";
                webkit_web_view_evaluate_javascript(webview, script.c_str(), -1,
                    nullptr, nullptr, nullptr,
                    context_menu_run_js_finished, nullptr);
                break;
            }
            case ContextActionType::OpenInNewTab:
                if (!d->uri_arg.empty()) add_tab(d->uri_arg.c_str());
                break;
            case ContextActionType::OpenInCurrentTab:
                if (!d->uri_arg.empty()) webkit_web_view_load_uri(webview, d->uri_arg.c_str());
                break;
            case ContextActionType::DownloadUri:
                if (!d->uri_arg.empty()) {
                    if (d->uri_arg.rfind("data:image/", 0) == 0) {
                        save_data_image_uri(d->uri_arg);
                    } else {
                        WebKitDownload* dl = webkit_web_view_download_uri(webview, d->uri_arg.c_str());
                        if (dl) g_object_unref(dl);
                    }
                }
                break;
            case ContextActionType::SaveImage:
                if (!d->uri_arg.empty()) {
                    if (d->uri_arg.rfind("data:", 0) == 0) {
                        save_data_image_uri(d->uri_arg);
                    } else if (d->uri_arg.rfind("blob:", 0) == 0) {
                        std::string js =
                            "(()=>{"
                            "fetch(\"" + json_escape_str(d->uri_arg) + "\").then(r=>r.blob()).then(b=>{"
                            "const fr=new FileReader();"
                            "fr.onloadend=()=>{try{window.webkit.messageHandlers.wb_save_data_url.postMessage(String(fr.result||''));}catch(e){}};"
                            "fr.readAsDataURL(b);"
                            "}).catch(()=>{});"
                            "})();";
                        webkit_web_view_evaluate_javascript(webview, js.c_str(), -1,
                            nullptr, nullptr, nullptr, context_menu_run_js_finished, nullptr);
                    } else {
                        next_download_expects_image = true;
                        WebKitDownload* dl = webkit_web_view_download_uri(webview, d->uri_arg.c_str());
                        next_download_expects_image = false;
                        if (dl) g_object_unref(dl);
                    }
                }
                break;
            case ContextActionType::CopyUri:
                if (!d->uri_arg.empty()) {
                    GtkClipboard* cb = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
                    gtk_clipboard_set_text(cb, d->uri_arg.c_str(), (gint)d->uri_arg.size());
                    update_status_text(tr_full("已复制地址", "已複製位址", "Address copied"), TRUE);
                }
                break;
            case ContextActionType::PageBack:
                if (webkit_web_view_can_go_back(webview)) webkit_web_view_go_back(webview);
                break;
            case ContextActionType::PageForward:
                if (webkit_web_view_can_go_forward(webview)) webkit_web_view_go_forward(webview);
                break;
            case ContextActionType::PageReloadOrStop:
                webkit_web_view_reload(webview);
                break;
            case ContextActionType::PageBookmark:
                on_bookmark(nullptr, nullptr);
                break;
            case ContextActionType::PageSave: {
                const gchar* cur_uri = webkit_web_view_get_uri(webview);
                if (cur_uri && *cur_uri) {
                    WebKitDownload* dl = webkit_web_view_download_uri(webview, cur_uri);
                    if (dl) g_object_unref(dl);
                }
                break;
            }
            case ContextActionType::PageCopyUrl: {
                const gchar* cur_uri = webkit_web_view_get_uri(webview);
                if (cur_uri && *cur_uri) {
                    GtkClipboard* cb = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
                    gtk_clipboard_set_text(cb, cur_uri, -1);
                    update_status_text(tr_full("已复制页面网址", "已複製頁面網址", "Page URL copied"), TRUE);
                }
                break;
            }
        }
    }
}

static void populate_unified_context_menu(
    GtkMenuShell* menu_shell,
    GtkEntry* entry,
    WebKitWebView* webview,
    WebKitHitTestResult* hit
) {
    if (!menu_shell || !GTK_IS_MENU_SHELL(menu_shell)) return;
    const bool is_entry = (entry != nullptr && GTK_IS_ENTRY(entry));
    const bool is_webview = (webview != nullptr && WEBKIT_IS_WEB_VIEW(webview));
    if (!is_entry && !is_webview) return;

    GObject* target_obj = is_entry ? G_OBJECT(entry) : G_OBJECT(webview);

    auto append_action_item = [&](const char* zh, const char* zhtw, const char* en,
                                   gboolean sensitive, ContextActionType action,
                                   const std::string& uri_arg = "") {
        GtkWidget* item = gtk_menu_item_new_with_label(tr_full(zh, zhtw, en));
        gtk_widget_set_sensitive(item, sensitive);

        auto* item_data = new UnifiedMenuItemData{target_obj, is_entry, action, uri_arg, TRUE};
        g_object_weak_ref(target_obj, on_unified_target_weak_notify, item_data);
        g_signal_connect_data(item, "activate",
            G_CALLBACK(on_unified_menu_item_activate),
            item_data,
            on_unified_menu_item_destroy,
            (GConnectFlags)0);
        gtk_menu_shell_append(menu_shell, item);
    };

    if (is_entry) {
        gint start_pos = 0, end_pos = 0;
        const gboolean has_selection = gtk_editable_get_selection_bounds(GTK_EDITABLE(entry), &start_pos, &end_pos) && (start_pos != end_pos);
        const gchar* current_text = gtk_entry_get_text(entry);
        const gboolean has_text = (current_text && *current_text);
        append_action_item("剪切", "剪下", "Cut", has_selection, ContextActionType::Cut);
        append_action_item("复制", "複製", "Copy", has_selection, ContextActionType::Copy);
        append_action_item("粘贴", "貼上", "Paste", TRUE, ContextActionType::Paste);
        append_action_item("删除", "刪除", "Delete", has_selection, ContextActionType::Delete);
        gtk_menu_shell_append(menu_shell, gtk_separator_menu_item_new());
        append_action_item("全选", "全選", "Select all", has_text, ContextActionType::SelectAll);
        append_action_item("搜索选中文本", "搜尋選取文字", "Search selected text", has_selection, ContextActionType::SearchSelected);
        return;
    }

    bool added_section = false;
    const gchar* link_uri = hit ? webkit_hit_test_result_get_link_uri(hit) : nullptr;
    const gchar* image_uri = hit ? webkit_hit_test_result_get_image_uri(hit) : nullptr;
    const gboolean is_link = hit && (webkit_hit_test_result_context_is_link(hit) || (link_uri && *link_uri));
    const gboolean is_image = hit && (webkit_hit_test_result_context_is_image(hit) || (image_uri && *image_uri));
    const gboolean is_editable = hit && webkit_hit_test_result_context_is_editable(hit);
    const gboolean is_selection = hit && webkit_hit_test_result_context_is_selection(hit);

    if (is_link && link_uri && *link_uri) {
        append_action_item("在新标签页中打开链接", "在新分頁中開啟連結", "Open link in new tab", TRUE, ContextActionType::OpenInNewTab, link_uri);
        append_action_item("链接另存为...", "另存連結為...", "Save link as...", TRUE, ContextActionType::DownloadUri, link_uri);
        append_action_item("复制链接地址", "複製連結位址", "Copy link address", TRUE, ContextActionType::CopyUri, link_uri);
        added_section = true;
    }
    if (is_image && image_uri && *image_uri) {
        if (added_section) gtk_menu_shell_append(menu_shell, gtk_separator_menu_item_new());
        append_action_item("在新标签页中查看图片", "在新分頁中檢視圖片", "Open image in new tab", TRUE, ContextActionType::OpenInNewTab, image_uri);
        append_action_item("查看图片", "檢視圖片", "View image", TRUE, ContextActionType::OpenInCurrentTab, image_uri);
        append_action_item("保存图片...", "儲存圖片...", "Save image as...", TRUE, ContextActionType::SaveImage, image_uri);
        append_action_item("复制图片地址", "複製圖片位址", "Copy image address", TRUE, ContextActionType::CopyUri, image_uri);
        added_section = true;
    }

    if (added_section) {
        gtk_menu_shell_append(menu_shell, gtk_separator_menu_item_new());
    }

    // 共用页面导航与操作（所有网页右键场景均保留）
    const gboolean can_back = webkit_web_view_can_go_back(webview);
    const gboolean can_fwd = webkit_web_view_can_go_forward(webview);
    append_action_item("后退", "後退", "Back", can_back, ContextActionType::PageBack);
    append_action_item("前进", "前進", "Forward", can_fwd, ContextActionType::PageForward);
    append_action_item("重新加载", "重新載入", "Reload", TRUE, ContextActionType::PageReloadOrStop);
    gtk_menu_shell_append(menu_shell, gtk_separator_menu_item_new());

    const gchar* cur_uri = webkit_web_view_get_uri(webview);
    bool bookmarked = false;
    if (cur_uri && *cur_uri) {
        for (const auto& bm : bookmark_list) {
            if (bm.url == cur_uri) { bookmarked = true; break; }
        }
    }
    if (bookmarked) {
        append_action_item("取消收藏此页", "取消收藏此頁", "Remove bookmark", TRUE, ContextActionType::PageBookmark);
    } else {
        append_action_item("收藏此页", "收藏此頁", "Bookmark this page", TRUE, ContextActionType::PageBookmark);
    }
    append_action_item("另存页面为...", "另存頁面為...", "Save page as...", (cur_uri && *cur_uri), ContextActionType::PageSave);
    append_action_item("复制当前页面网址", "複製目前頁面網址", "Copy page URL", (cur_uri && *cur_uri), ContextActionType::PageCopyUrl);

    gtk_menu_shell_append(menu_shell, gtk_separator_menu_item_new());
    if (is_editable) {
        append_action_item("剪切", "剪下", "Cut", TRUE, ContextActionType::Cut);
        append_action_item("复制", "複製", "Copy", TRUE, ContextActionType::Copy);
        append_action_item("粘贴", "貼上", "Paste", TRUE, ContextActionType::Paste);
        append_action_item("删除", "刪除", "Delete", TRUE, ContextActionType::Delete);
        gtk_menu_shell_append(menu_shell, gtk_separator_menu_item_new());
    } else {
        append_action_item("复制", "複製", "Copy", is_selection, ContextActionType::Copy);
    }
    append_action_item("全选", "全選", "Select all", TRUE, ContextActionType::SelectAll);
    append_action_item("搜索选中文本", "搜尋選取文字", "Search selected text", is_selection, ContextActionType::SearchSelected);
    if (developer_extras_enabled) {
        gtk_menu_shell_append(menu_shell, gtk_separator_menu_item_new());
        GtkWidget* insp_item = gtk_menu_item_new_with_label(tr_full("检查元素", "檢查元素", "Inspect Element"));
        g_signal_connect(insp_item, "activate", G_CALLBACK(+[](GtkMenuItem*, gpointer data) {
            WebKitWebView* wv = WEBKIT_WEB_VIEW(data);
            if (wv && WEBKIT_IS_WEB_VIEW(wv)) {
                WebKitWebInspector* insp = webkit_web_view_get_inspector(wv);
                if (insp) webkit_web_inspector_show(insp);
            }
        }), webview);
        gtk_menu_shell_append(menu_shell, insp_item);
    }
}

void on_url_entry_populate_popup(GtkEntry* entry, GtkWidget* popup, gpointer) {
    if (!entry || !GTK_IS_ENTRY(entry) || !popup || !GTK_IS_MENU_SHELL(popup)) return;

    GList* children = gtk_container_get_children(GTK_CONTAINER(popup));
    for (GList* l = children; l != nullptr; l = l->next) {
        gtk_widget_destroy(GTK_WIDGET(l->data));
    }
    g_list_free(children);

    populate_unified_context_menu(GTK_MENU_SHELL(popup), entry, nullptr, nullptr);
    gtk_widget_show_all(popup);
}

void on_load_changed(WebKitWebView* web_view, WebKitLoadEvent load_event, gpointer user_data) {
    gboolean is_foreground = (GTK_WIDGET(web_view) == get_current_webview());
    if (is_foreground) update_navigation_state();

    if (load_event == WEBKIT_LOAD_STARTED) {
        clear_webview_sniffed_list(web_view);
        set_webview_visually_finished(web_view, false);
        set_webview_max_progress(web_view, 0.12);
        if (is_foreground) {
            update_status_text(tr_full("正在连接...", "正在連線...", "Connecting..."), FALSE);
            gtk_widget_show(progress_bar);
            gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), 0.12);
        }
    } else if (load_event == WEBKIT_LOAD_REDIRECTED) {
        if (is_foreground) update_status_text(tr_full("正在重定向...", "正在重新導向...", "Redirecting..."), FALSE);
    } else if (load_event == WEBKIT_LOAD_COMMITTED) {
        set_webview_max_progress(web_view, std::max(get_webview_max_progress(web_view), 0.25));
        if (is_foreground) {
            update_status_text(tr_full("等待响应...", "等待回應...", "Waiting for response..."), FALSE);
            if (!is_typing && url_entry && GTK_IS_ENTRY(url_entry)) {
                const gchar* uri = webkit_web_view_get_uri(web_view);
                gtk_entry_set_text(GTK_ENTRY(url_entry), uri ? uri : "");
            }
        }
    } else if (load_event == WEBKIT_LOAD_FINISHED) {
        set_webview_visually_finished(web_view, true);
        set_webview_max_progress(web_view, 1.0);
        run_selection_toolbar_script(web_view);
        run_dom_sniffer_script(web_view);
        if (is_foreground) {
            gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), 1.0);
            g_timeout_add(220, hide_progress_if_idle, NULL);
            update_status_text(tr_full("完成", "完成", "Done"), TRUE);
        }

        const gchar* uri = webkit_web_view_get_uri(web_view);
        const gchar* title = webkit_web_view_get_title(web_view);
        save_history(uri, title);

        if (is_foreground && !is_typing && url_entry && GTK_IS_ENTRY(url_entry)) {
            gtk_entry_set_text(GTK_ENTRY(url_entry), uri ? uri : "");
        }
    }
}

std::string html_escape(const char* value) {
    gchar* escaped = g_markup_escape_text(value ? value : "", -1);
    std::string result = escaped ? escaped : "";
    g_free(escaped);
    return result;
}

std::string error_reason(GError* error) {
    if (!error) return tr_full("未知网络错误，请稍后重试。", "未知網路錯誤，請稍後重試。", "An unknown network error occurred. Please try again.");
    if (error->domain == WEBKIT_NETWORK_ERROR) {
        switch (error->code) {
            case WEBKIT_NETWORK_ERROR_FAILED: return tr_full("无法连接到服务器。请检查网络连接、代理或服务器状态后重试。", "無法連線到伺服器。請檢查網路連線、代理或伺服器狀態後重試。", "Could not connect to the server. Check your connection, proxy, or server status and try again.");
            case WEBKIT_NETWORK_ERROR_TRANSPORT: return tr_full("与服务器通信时连接中断。请检查网络后重试。", "與伺服器通訊時連線中斷。請檢查網路後重試。", "The connection was interrupted while communicating with the server. Check your network and try again.");
            case WEBKIT_NETWORK_ERROR_FILE_DOES_NOT_EXIST: return tr_full("服务器上的请求资源不存在，请检查网址是否正确。", "伺服器上的請求資源不存在，請檢查網址是否正確。", "The requested resource does not exist on the server. Check the URL.");
            case WEBKIT_NETWORK_ERROR_UNKNOWN_PROTOCOL: return tr_full("浏览器无法识别该网址协议。请检查网址是否以 http:// 或 https:// 开头。", "瀏覽器無法識別該網址協定。請檢查網址是否以 http:// 或 https:// 開頭。", "The browser does not recognize this URL scheme. Check that it uses http:// or https://.");
            default: break;
        }
    }
    if (error->domain == WEBKIT_POLICY_ERROR)
        return tr_full("浏览器策略阻止了此次访问，可能是网址、证书或页面权限问题。", "瀏覽器策略阻止了此次存取，可能是網址、憑證或頁面權限問題。", "The browser policy blocked this navigation. The URL, certificate, or page permissions may be responsible.");
    if (error->domain == G_IO_ERROR && error->code == G_IO_ERROR_TIMED_OUT)
        return tr_full("网页加载超时。服务器没有在规定时间内响应，请稍后重试。", "網頁載入逾時。伺服器沒有在規定時間內回應，請稍後重試。", "The page load timed out. The server did not respond in time. Please try again later.");
    std::string message = error->message ? error->message : "";
    std::string lower = message;
    for (char& c : lower) c = (char)g_ascii_tolower(c);
    if (lower.find("resolve") != std::string::npos || lower.find("dns") != std::string::npos || lower.find("name or service not known") != std::string::npos)
        return tr_full("无法解析服务器地址。请检查网址拼写、DNS 或网络连接。", "無法解析伺服器位址。請檢查網址拼字、DNS 或網路連線。", "The server address could not be resolved. Check the URL, DNS, or network connection.");
    if (lower.find("refused") != std::string::npos || message.find("拒绝") != std::string::npos)
        return tr_full("服务器拒绝了连接请求。服务器可能暂时不可用，或没有开放对应端口。", "伺服器拒絕了連線請求。伺服器可能暫時不可用，或沒有開放對應連接埠。", "The server refused the connection. It may be unavailable or not accepting connections on that port.");
    if (lower.find("timed out") != std::string::npos || lower.find("timeout") != std::string::npos)
        return tr_full("网页加载超时。请检查网络连接，或稍后重新加载。", "網頁載入逾時。請檢查網路連線，或稍後重新載入。", "The page load timed out. Check your connection or reload later.");
    if (lower.find("certificate") != std::string::npos || lower.find("tls") != std::string::npos || lower.find("ssl") != std::string::npos)
        return tr_full("安全连接建立失败，可能是网站证书无效或设备时间不正确。", "安全連線建立失敗，可能是網站憑證無效或裝置時間不正確。", "A secure connection could not be established. The site certificate may be invalid or the device clock may be incorrect.");
    return tr_full("网页无法完成加载。请检查网络连接、网址是否正确，或稍后重试。", "網頁無法完成載入。請檢查網路連線、網址是否正確，或稍後重試。", "The page could not be loaded. Check your network connection and URL, or try again later.");
}

std::string error_code_name(GError* error) {
    if (!error) return "UNKNOWN";
    if (error->domain == WEBKIT_NETWORK_ERROR) {
        switch (error->code) {
            case WEBKIT_NETWORK_ERROR_FAILED: return "WEBKIT_NETWORK_ERROR_FAILED";
            case WEBKIT_NETWORK_ERROR_TRANSPORT: return "WEBKIT_NETWORK_ERROR_TRANSPORT";
            case WEBKIT_NETWORK_ERROR_FILE_DOES_NOT_EXIST: return "WEBKIT_NETWORK_ERROR_FILE_DOES_NOT_EXIST";
            case WEBKIT_NETWORK_ERROR_UNKNOWN_PROTOCOL: return "WEBKIT_NETWORK_ERROR_UNKNOWN_PROTOCOL";
            case WEBKIT_NETWORK_ERROR_CANCELLED: return "WEBKIT_NETWORK_ERROR_CANCELLED";
            default: return "WEBKIT_NETWORK_ERROR";
        }
    }
    if (error->domain == WEBKIT_POLICY_ERROR) return "WEBKIT_POLICY_ERROR";
    if (error->domain == G_IO_ERROR) return "G_IO_ERROR";
    return g_quark_to_string(error->domain) ? g_quark_to_string(error->domain) : "UNKNOWN_ERROR_DOMAIN";
}

gboolean on_load_failed(WebKitWebView* web_view, WebKitLoadEvent load_event, const gchar* failing_uri, GError* error, gpointer user_data) {
    if (error && (g_error_matches(error, WEBKIT_PLUGIN_ERROR, WEBKIT_PLUGIN_ERROR_WILL_HANDLE_LOAD) ||
                  g_error_matches(error, WEBKIT_PLUGIN_ERROR, WEBKIT_PLUGIN_ERROR_CANNOT_FIND_PLUGIN))) {
        return TRUE;
    }
    if (error && (g_error_matches(error, WEBKIT_NETWORK_ERROR, WEBKIT_NETWORK_ERROR_CANCELLED) ||
                  g_error_matches(error, G_IO_ERROR, G_IO_ERROR_CANCELLED))) {
        if (GTK_WIDGET(web_view) == get_current_webview() && progress_bar && !webkit_web_view_is_loading(web_view)) {
            gtk_widget_hide(progress_bar);
        }
        return TRUE;
    }
    if (error && error->message && (strstr(error->message, "cancelled") || strstr(error->message, "Cancelled"))) {
        if (GTK_WIDGET(web_view) == get_current_webview() && progress_bar && !webkit_web_view_is_loading(web_view)) {
            gtk_widget_hide(progress_bar);
        }
        return TRUE;
    }

    const gchar* uri = failing_uri ? failing_uri : "";
    const std::string reason = error_reason(error);
    const std::string escaped_reason = html_escape(reason.c_str());
    const std::string escaped_uri = html_escape(uri);
    const std::string escaped_detail = html_escape(error && error->message ? error->message : "Unknown error");
    const std::string code_text = error_code_name(error) + (error ? " (" + std::to_string(error->code) + ")" : "");
    const std::string escaped_code = html_escape(code_text.c_str());
    const bool dark = ui_theme == "dark";
    const std::string bg = dark ? "#1c1b22" : "#f9f9fb";
    const std::string fg = dark ? "#fbfbfe" : "#15141a";
    const std::string muted = dark ? "#cfcfd8" : "#5b5b66";
    const std::string panel = dark ? "#2b2a33" : "#f0f0f4";
    std::string html =
        "<!doctype html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'>"
        "<title>" + std::string(tr_full("网页无法访问", "網頁無法存取", "This site can’t be reached")) + "</title><style>"
        "*{box-sizing:border-box}html,body{min-height:100%;margin:0;font-family:Arial,'Noto Sans CJK SC',sans-serif;background:" + bg + ";color:" + fg + ";}"
        "body{padding:clamp(18px,5vw,42px)}.wrap{width:100%;max-width:780px;margin:clamp(12px,7vh,64px) auto 32px;}"
        ".x{color:#e53935;font-size:64px;font-weight:700;line-height:1;margin:0 0 18px 0;}"
        "h1{font-size:clamp(24px,4vw,32px);line-height:1.25;margin:0 0 14px;font-weight:650;}"
        "p{font-size:16px;line-height:1.75;color:" + muted + ";margin:0 0 14px;overflow-wrap:anywhere;word-break:break-word;}"
        ".url{display:block;margin:18px 0;padding:12px 14px;border-radius:9px;background:" + panel + ";overflow-wrap:anywhere;word-break:break-all;}"
        "a{color:#0060df;text-decoration:none}a:hover{text-decoration:underline}"
        ".details{margin-top:22px;padding:16px;border-radius:10px;background:" + panel + ";overflow-wrap:anywhere;word-break:break-word;}"
        ".detail-title{font-weight:600;margin-bottom:8px;color:" + fg + ";}.code{font-family:monospace;font-size:13px;line-height:1.6;}"
        ".raw{margin-top:8px;color:" + muted + ";white-space:pre-wrap;}"
        "@media(max-width:480px){body{padding:18px}.wrap{margin:18px auto}.x{font-size:54px}p{font-size:15px}}"
        "</style></head><body><main class='wrap'>"
        "<div class='x'>×</div><h1>" + std::string(tr_full("网页无法访问", "網頁無法存取", "This site can’t be reached")) + "</h1>"
        "<p>" + escaped_reason + "</p>"
        "<div class='url'><a target='_blank' rel='noopener' href='" + escaped_uri + "'>" + escaped_uri + "</a></div>"
        "<section class='details'><div class='detail-title'>" + std::string(tr_full("错误详情", "錯誤詳情", "Error details")) + "</div>"
        "<div class='code'>" + std::string(tr_full("错误码：", "錯誤碼：", "Error code: ")) + escaped_code + "</div>"
        "<div class='raw'>" + escaped_detail + "</div></section></main></body></html>";

    if (GTK_WIDGET(web_view) == get_current_webview()) {
        gtk_widget_hide(progress_bar);
        update_status_text(tr_full("网页无法访问", "網頁無法存取", "Page unavailable"), FALSE);
    }
    webkit_web_view_load_alternate_html(web_view, html.c_str(), uri, NULL);
    return TRUE;
}

static gboolean delayed_recover_web_view(gpointer data) {
    WebKitWebView* web_view = WEBKIT_WEB_VIEW(data);
    if (web_view && WEBKIT_IS_WEB_VIEW(web_view)) {
        const gchar* uri = webkit_web_view_get_uri(web_view);
        if (uri && *uri) {
            webkit_web_view_load_uri(web_view, uri);
        } else {
            webkit_web_view_reload(web_view);
        }
    }
    return G_SOURCE_REMOVE;
}

void on_web_process_terminated(WebKitWebView* web_view, WebKitWebProcessTerminationReason reason, gpointer) {
    if (!web_view || reason == WEBKIT_WEB_PROCESS_TERMINATED_BY_API) return;
    g_idle_add_full(G_PRIORITY_DEFAULT_IDLE, delayed_recover_web_view, g_object_ref(web_view), g_object_unref);
}

void on_url_activate(GtkWidget* widget, gpointer data) {
    if (!url_entry || !GTK_IS_ENTRY(url_entry)) return;
    std::string raw = trim_whitespace(gtk_entry_get_text(GTK_ENTRY(url_entry)));
    if (raw == "about:preferences" || raw == "about:settings") {
        is_typing = FALSE;
        open_preferences_tab("general");
        return;
    }
    if (raw == "about:about") {
        is_typing = FALSE;
        open_preferences_tab("about");
        return;
    }
    if (raw == "about:library" || raw == "about:history") {
        is_typing = FALSE;
        open_preferences_tab("history");
        return;
    }
    if (raw == "about:bookmarks") {
        is_typing = FALSE;
        open_preferences_tab("bookmarks");
        return;
    }
    if (raw == "about:permissions") {
        is_typing = FALSE;
        open_preferences_tab("permissions");
        return;
    }
    if (raw == "about:cookies") {
        is_typing = FALSE;
        open_preferences_tab("cookies");
        return;
    }
    if (raw == "about:home") {
        is_typing = FALSE;
        add_home_tab();
        return;
    }

    std::string target = resolve_input(raw.c_str());
    is_typing = FALSE;
    if (target.empty()) {
        if (!raw.empty()) {
            update_status_text(tr_full("无搜索引擎，请输入完整网址", "無搜尋引擎，請輸入完整網址", "No search engine; enter full URL"), TRUE);
        }
        return;
    }
    navigate_in_current_or_new_tab(target.c_str());
}

void apply_page_zoom(GtkWidget* view) {
    if (!view || !WEBKIT_IS_WEB_VIEW(view)) return;
    const gint width = gtk_widget_get_allocated_width(view);
    if (width <= 0) return;
    double zoom = (double)width / 1366.0;
    if (zoom < 0.3) zoom = 0.3;
    if (zoom > 1.0) zoom = 1.0;
    zoom *= (page_zoom_percent / 50.0) * 0.72;
    if (zoom < 0.15) zoom = 0.15;
    if (zoom > 2.0) zoom = 2.0;
    const double current = webkit_web_view_get_zoom_level(WEBKIT_WEB_VIEW(view));
    if (std::fabs(current - zoom) > 0.01)
        webkit_web_view_set_zoom_level(WEBKIT_WEB_VIEW(view), zoom);
}

gboolean delayed_webview_zoom(gpointer) {
    resize_timer_id = 0;
    GtkWidget* view = get_current_webview();
    if (view) apply_page_zoom(view);
    return G_SOURCE_REMOVE;
}

void on_window_size_allocate(GtkWidget*, GtkAllocation*, gpointer) {
    if (resize_timer_id > 0) {
        g_source_remove(resize_timer_id);
        resize_timer_id = 0;
    }
    resize_timer_id = g_timeout_add(40, delayed_webview_zoom, NULL);
}

void apply_zoom_to_all_tabs() {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return;
    for (int i = 0; i < gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook)); ++i) {
        GtkWidget* page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), i);
        GtkWidget* view = get_webview_from_page(page);
        if (view) apply_page_zoom(view);
    }
}

void apply_settings_to_webview(WebKitWebView* webview) {
    if (!webview || !WEBKIT_IS_WEB_VIEW(webview)) return;
    WebKitSettings* settings = webkit_web_view_get_settings(webview);
    if (!settings) return;
    webkit_settings_set_media_playback_requires_user_gesture(settings, media_requires_gesture);
    webkit_settings_set_enable_javascript(settings, javascript_enabled);
    webkit_settings_set_enable_webgl(settings, webgl_enabled);
    webkit_settings_set_enable_smooth_scrolling(settings, smooth_scrolling_enabled);
    webkit_settings_set_auto_load_images(settings, auto_load_images);
    webkit_settings_set_enable_page_cache(settings, page_cache_enabled);
    webkit_settings_set_enable_webaudio(settings, webaudio_enabled);
    webkit_settings_set_enable_developer_extras(settings, developer_extras_enabled);
    webkit_settings_set_enable_mediasource(settings, TRUE);
    webkit_settings_set_enable_encrypted_media(settings, TRUE);
    webkit_settings_set_enable_fullscreen(settings, TRUE);
    webkit_settings_set_enable_write_console_messages_to_stdout(settings, FALSE);
}

void apply_web_settings_to_all_tabs(bool reload_for_lang) {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return;
    for (int i = 0; i < gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook)); ++i) {
        GtkWidget* page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), i);
        GtkWidget* view = get_webview_from_page(page);
        if (view) {
            apply_settings_to_webview(WEBKIT_WEB_VIEW(view));
            if (reload_for_lang) webkit_web_view_reload(WEBKIT_WEB_VIEW(view));
        }
    }
}

static void run_selection_toolbar_script(WebKitWebView* view) {
    if (!view || !WEBKIT_IS_WEB_VIEW(view)) return;
    const char* copy_label = ui_language == "en" ? "Copy" :
        (ui_language == "zh-TW" ? "複製" : "复制");
    const char* search_label = ui_language == "en" ? "Search" :
        (ui_language == "zh-TW" ? "搜尋" : "搜索");
    const char* select_label = ui_language == "en" ? "Select all" :
        (ui_language == "zh-TW" ? "全選" : "全选");

    std::string js = "window.__wbSearchUrl='" + json_escape_str(get_search_url_prefix()) + "';" + R"JS((() => {
      if (window.__wbSelectionToolbarInstalled) return;
      window.__wbSelectionToolbarInstalled = true;
      const selectable = document.createElement('style');
      selectable.textContent = '* { -webkit-user-select: text !important; user-select: text !important; }';
      (document.head || document.documentElement).appendChild(selectable);
      const labels = {copy:')JS' + std::string(copy_label) + R"JS(',search:')JS' +
          std::string(search_label) + R"JS(',all:')JS' + std::string(select_label) + R"JS('};
      const bar = document.createElement('div');
      bar.id = '__wb_selection_toolbar';
      bar.style.cssText = 'display:none;position:fixed;z-index:2147483647;padding:5px;gap:4px;' +
        'background:#252b35;color:white;border:1px solid #596575;border-radius:9px;' +
        'box-shadow:0 3px 14px #0008;font:14px sans-serif;';
      function button(text, fn) {
        const b=document.createElement('button'); b.textContent=text;
        b.style.cssText='border:0;border-radius:6px;padding:7px 10px;background:#3b4655;color:white;font:inherit;';
        b.addEventListener('mousedown', e=>e.preventDefault());
        b.addEventListener('click', fn); bar.appendChild(b);
      }
      button(labels.copy, () => {
        const text=String(window.getSelection());
        if (!text) return;
        const done=document.execCommand('copy');
        if (!done && navigator.clipboard && navigator.clipboard.writeText)
          navigator.clipboard.writeText(text).catch(()=>{});
        bar.style.display='none';
      });
      button(labels.search, () => {
        const text=String(window.getSelection()).trim();
        const p=window.__wbSearchUrl||'';
        if (!text || !p) return;
        location.href=p.includes('%s')?p.replace('%s',encodeURIComponent(text)):(p+encodeURIComponent(text));
      });
      button(labels.all, () => { document.execCommand('selectAll'); });
      (document.body || document.documentElement).appendChild(bar);
      function update() {
        const sel=window.getSelection();
        if (!sel || sel.isCollapsed || !String(sel).trim()) { bar.style.display='none'; return; }
        const r=sel.getRangeAt(0).getBoundingClientRect();
        if (!r || (!r.width && !r.height)) { bar.style.display='none'; return; }
        bar.style.display='flex';
        const x=Math.max(4,Math.min(window.innerWidth-bar.offsetWidth-4,r.left+(r.width-bar.offsetWidth)/2));
        const y=Math.max(4,r.top-bar.offsetHeight-9);
        bar.style.left=x+'px'; bar.style.top=y+'px';
      }
      document.addEventListener('mouseup',()=>setTimeout(update,30),true);
      document.addEventListener('keyup',update,true);
      document.addEventListener('touchend',()=>setTimeout(update,80),true);
      document.addEventListener('scroll',()=>{ if (bar.style.display!=='none') update(); },true);
      document.addEventListener('mousedown',e=>{if (!bar.contains(e.target)) setTimeout(()=> {
        if (!String(window.getSelection()).trim()) bar.style.display='none';
      },100);},true);
    })();)JS";
    webkit_web_view_evaluate_javascript(view, js.c_str(), -1,
        nullptr, nullptr, nullptr,
        context_menu_run_js_finished, nullptr);
}

void update_search_engine_in_all_tabs() {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return;
    std::string js = "window.__wbSearchUrl='" + json_escape_str(get_search_url_prefix()) + "';";
    for (int i = 0; i < gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook)); ++i) {
        GtkWidget* page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), i);
        GtkWidget* view = get_webview_from_page(page);
        if (view && WEBKIT_IS_WEB_VIEW(view)) {
            webkit_web_view_evaluate_javascript(WEBKIT_WEB_VIEW(view), js.c_str(), -1,
                nullptr, nullptr, nullptr,
                context_menu_run_js_finished, nullptr);
        }
    }
}

gboolean on_webview_context_menu(WebKitWebView* view, WebKitContextMenu*,
        GdkEvent* event, WebKitHitTestResult* hit_test_result, gpointer) {
    if (!view || !WEBKIT_IS_WEB_VIEW(view)) return TRUE;
    GtkWidget* menu = gtk_menu_new();
    gtk_menu_attach_to_widget(GTK_MENU(menu), GTK_WIDGET(view), NULL);
    g_signal_connect(menu, "selection-done", G_CALLBACK(+[](GtkWidget* m, gpointer) {
        g_idle_add(+[](gpointer data) -> gboolean {
            GtkWidget* w = GTK_WIDGET(data);
            if (w && GTK_IS_WIDGET(w)) gtk_widget_destroy(w);
            return G_SOURCE_REMOVE;
        }, m);
    }), NULL);
    populate_unified_context_menu(GTK_MENU_SHELL(menu), nullptr, view, hit_test_result);
    gtk_widget_show_all(menu);
    gtk_menu_popup_at_pointer(GTK_MENU(menu), event);
    return TRUE;
}

void close_tab_at_index(int page_idx) {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return;
    if (page_idx < 0 || page_idx >= gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook))) return;
    gtk_notebook_remove_page(GTK_NOTEBOOK(notebook), page_idx);
    if (gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook)) == 0) {
        add_home_tab();
    } else {
        sync_tab_bar();
        update_navigation_state();
    }
}

void sync_tab_bar(int explicit_current) {
    if (!tab_bar_box || !notebook || !GTK_IS_NOTEBOOK(notebook)) return;
    GList* children = gtk_container_get_children(GTK_CONTAINER(tab_bar_box));
    for (GList* l = children; l != nullptr; l = l->next) {
        gtk_widget_destroy(GTK_WIDGET(l->data));
    }
    g_list_free(children);

    const int n_pages = gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook));
    const int current_page = (explicit_current >= 0) ? explicit_current : gtk_notebook_get_current_page(GTK_NOTEBOOK(notebook));

    for (int i = 0; i < n_pages; ++i) {
        GtkWidget* page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), i);
        const char* ptype = get_page_type(page);
        std::string display_title;

        bool is_pref = (strcmp(ptype, "preferences") == 0);
        bool is_home = (strcmp(ptype, "home") == 0);
        if (is_home) {
            display_title = tr_full("新标签页", "新分頁", "New Tab");
        } else if (is_pref) {
            if (pref_current_page == "history") display_title = tr_full("历史记录", "歷史記錄", "History");
            else if (pref_current_page == "bookmarks") display_title = tr_full("书签管理", "書籤管理", "Bookmarks");
            else if (pref_current_page == "cookies") display_title = tr_full("Cookies 管理", "Cookies 管理", "Cookies");
            else if (pref_current_page == "permissions") display_title = tr_full("网站权限管理", "網站權限管理", "Permissions");
            else if (pref_current_page == "about") display_title = tr_full("关于 WebBrowser", "關於 WebBrowser", "About WebBrowser");
            else display_title = tr_full("设置", "設定", "Settings");
        } else {
            GtkWidget* wv = get_webview_from_page(page);
            const gchar* title = (wv && WEBKIT_IS_WEB_VIEW(wv)) ? webkit_web_view_get_title(WEBKIT_WEB_VIEW(wv)) : nullptr;
            display_title = (title && *title) ? title : tr_full("新标签页", "新分頁", "New tab");
        }

        GtkWidget* pill = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 2);
        GtkStyleContext* sc = gtk_widget_get_style_context(pill);
        gtk_style_context_add_class(sc, i == current_page ? "tab-pill-active" : "tab-pill");

        GtkWidget* tab_btn = gtk_button_new();
        gtk_widget_set_can_focus(tab_btn, FALSE);
        gtk_button_set_relief(GTK_BUTTON(tab_btn), GTK_RELIEF_NONE);
        gtk_style_context_add_class(gtk_widget_get_style_context(tab_btn), "flat");
        GtkWidget* tab_inner = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
        if (is_home) {
            GdkPixbuf* logo_pb = get_cached_app_icon(14);
            if (logo_pb) {
                GtkWidget* logo_img = gtk_image_new_from_pixbuf(logo_pb);
                gtk_widget_set_halign(logo_img, GTK_ALIGN_CENTER);
                gtk_widget_set_valign(logo_img, GTK_ALIGN_CENTER);
                gtk_box_pack_start(GTK_BOX(tab_inner), logo_img, FALSE, FALSE, 0);
            } else {
                gtk_box_pack_start(GTK_BOX(tab_inner), create_vector_icon(ICON_APP_LOGO, 14), FALSE, FALSE, 0);
            }
        } else if (is_pref) {
            if (pref_current_page == "about") {
                GdkPixbuf* logo_pb = get_cached_app_icon(14);
                if (logo_pb) {
                    GtkWidget* logo_img = gtk_image_new_from_pixbuf(logo_pb);
                    gtk_widget_set_halign(logo_img, GTK_ALIGN_CENTER);
                    gtk_widget_set_valign(logo_img, GTK_ALIGN_CENTER);
                    gtk_box_pack_start(GTK_BOX(tab_inner), logo_img, FALSE, FALSE, 0);
                } else {
                    gtk_box_pack_start(GTK_BOX(tab_inner), create_vector_icon(ICON_APP_LOGO, 14), FALSE, FALSE, 0);
                }
            } else {
                IconType picon = ICON_SETTINGS;
                if (pref_current_page == "history") picon = ICON_HISTORY;
                else if (pref_current_page == "bookmarks") picon = ICON_BOOKMARKS;
                gtk_box_pack_start(GTK_BOX(tab_inner), create_vector_icon(picon, 14), FALSE, FALSE, 0);
            }
        } else {
            GtkWidget* wv = get_webview_from_page(page);
            cairo_surface_t* fav = (wv && WEBKIT_IS_WEB_VIEW(wv)) ? webkit_web_view_get_favicon(WEBKIT_WEB_VIEW(wv)) : nullptr;
            if (fav) {
                gtk_box_pack_start(GTK_BOX(tab_inner), create_favicon_widget(fav, 14), FALSE, FALSE, 0);
            } else {
                gtk_box_pack_start(GTK_BOX(tab_inner), create_vector_icon(ICON_GLOBE, 14), FALSE, FALSE, 0);
            }
        }
        GtkWidget* tab_lbl = gtk_label_new(display_title.c_str());
        gtk_label_set_ellipsize(GTK_LABEL(tab_lbl), PANGO_ELLIPSIZE_END);
        gtk_label_set_width_chars(GTK_LABEL(tab_lbl), 8);
        gtk_label_set_max_width_chars(GTK_LABEL(tab_lbl), 20);
        gtk_label_set_xalign(GTK_LABEL(tab_lbl), 0.0f);
        gtk_box_pack_start(GTK_BOX(tab_inner), tab_lbl, TRUE, TRUE, 0);
        gtk_container_add(GTK_CONTAINER(tab_btn), tab_inner);
        g_signal_connect(tab_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
            int idx = GPOINTER_TO_INT(data);
            if (notebook && GTK_IS_NOTEBOOK(notebook)) gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), idx);
        }), GINT_TO_POINTER(i));

        GtkWidget* close_btn = gtk_button_new();
        gtk_widget_set_can_focus(close_btn, FALSE);
        gtk_container_add(GTK_CONTAINER(close_btn), create_vector_icon(ICON_CLOSE, 12));
        gtk_button_set_relief(GTK_BUTTON(close_btn), GTK_RELIEF_NONE);
        gtk_style_context_add_class(gtk_widget_get_style_context(close_btn), "flat");
        gtk_widget_set_tooltip_text(close_btn, tr_full("关闭标签页", "關閉分頁", "Close tab"));
        g_signal_connect(close_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
            close_tab_at_index(GPOINTER_TO_INT(data));
        }), GINT_TO_POINTER(i));

        gtk_box_pack_start(GTK_BOX(pill), tab_btn, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(pill), close_btn, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(tab_bar_box), pill, FALSE, FALSE, 0);
    }

    GtkWidget* add_btn = gtk_button_new();
    gtk_widget_set_can_focus(add_btn, FALSE);
    gtk_container_add(GTK_CONTAINER(add_btn), create_vector_icon(ICON_PLUS, 14));
    gtk_button_set_relief(GTK_BUTTON(add_btn), GTK_RELIEF_NONE);
    gtk_style_context_add_class(gtk_widget_get_style_context(add_btn), "flat");
    gtk_widget_set_tooltip_text(add_btn, tr_full("新建标签页", "新增分頁", "New tab"));
    g_signal_connect(add_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        add_home_tab();
    }), NULL);
    gtk_box_pack_start(GTK_BOX(tab_bar_box), add_btn, FALSE, FALSE, 0);

    gtk_widget_show_all(tab_bar_box);
}

static std::string get_origin_from_uri(const char* raw_uri) {
    if (!raw_uri || !*raw_uri) return "";
    std::string uri(raw_uri);
    size_t scheme_pos = uri.find("://");
    if (scheme_pos != std::string::npos) {
        size_t host_start = scheme_pos + 3;
        size_t path_start = uri.find('/', host_start);
        if (path_start != std::string::npos) {
            return uri.substr(0, path_start);
        }
        return uri;
    }
    return uri;
}

static std::string permission_key_from_request(WebKitPermissionRequest* request) {
    if (WEBKIT_IS_NOTIFICATION_PERMISSION_REQUEST(request)) return "notifications";
    if (WEBKIT_IS_MEDIA_KEY_SYSTEM_PERMISSION_REQUEST(request)) return "drm";
#ifdef WEBKIT_IS_POINTER_LOCK_PERMISSION_REQUEST
    if (WEBKIT_IS_POINTER_LOCK_PERMISSION_REQUEST(request)) return "pointer_lock";
#endif
#ifdef WEBKIT_IS_CLIPBOARD_PERMISSION_REQUEST
    if (WEBKIT_IS_CLIPBOARD_PERMISSION_REQUEST(request)) return "clipboard";
#endif
#ifdef WEBKIT_IS_WEBSITE_DATA_ACCESS_PERMISSION_REQUEST
    if (WEBKIT_IS_WEBSITE_DATA_ACCESS_PERMISSION_REQUEST(request)) return "storage_access";
#endif
    return "";
}

static std::string permission_key_display(const std::string& key) {
    if (key == "notifications") return tr_full("桌面通知", "桌面通知", "Notifications");
    if (key == "drm") return tr_full("受保护媒体 (DRM)", "受保護媒體 (DRM)", "Protected media (DRM)");
    if (key == "pointer_lock") return tr_full("鼠标锁定", "滑鼠鎖定", "Pointer lock");
    if (key == "clipboard") return tr_full("剪贴板读写", "剪貼簿讀寫", "Clipboard access");
    if (key == "storage_access") return tr_full("跨站数据访问", "跨站資料存取", "Cross-site storage access");
    return key;
}

static std::string normalize_origin_key(const std::string& raw_origin) {
    std::string s = trim_whitespace(raw_origin);
    if (s.empty()) return "";
    size_t scheme_pos = s.find("://");
    if (scheme_pos != std::string::npos) {
        std::string scheme = to_lower_ascii(s.substr(0, scheme_pos));
        size_t host_start = scheme_pos + 3;
        size_t path_start = s.find('/', host_start);
        std::string authority = (path_start != std::string::npos)
            ? s.substr(host_start, path_start - host_start)
            : s.substr(host_start);
        authority = to_lower_ascii(trim_whitespace(authority));
        if (authority.empty()) return "";
        return scheme + "://" + authority;
    }
    return to_lower_ascii(s);
}

void load_permissions() {
    permission_list.clear();
    ensure_dir_recursive(base_dir + "/permissions");
    FILE* f = fopen(permissions_file.c_str(), "r");
    if (!f) return;
    char buf[4096];
    while (fgets(buf, sizeof(buf), f)) {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
        if (trim_whitespace(line).empty()) continue;

        size_t p1 = line.find('|');
        if (p1 == std::string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == std::string::npos) continue;
        size_t p3 = line.find('|', p2 + 1);
        if (p3 == std::string::npos) continue;

        size_t p4 = line.find('|', p3 + 1);
        std::string ts = (p4 == std::string::npos) ? line.substr(p3 + 1) : line.substr(p3 + 1, p4 - p3 - 1);
        int hits = (p4 == std::string::npos) ? 1 : std::max(1, atoi(line.substr(p4 + 1).c_str()));

        PermissionItem item{
            normalize_origin_key(line.substr(0, p1)),
            trim_whitespace(line.substr(p1 + 1, p2 - p1 - 1)),
            trim_whitespace(line.substr(p2 + 1, p3 - p2 - 1)),
            trim_whitespace(ts).empty() ? now_time_string() : trim_whitespace(ts),
            hits
        };
        if (!item.origin.empty() && !item.perm_key.empty() &&
            (item.decision == "allow" || item.decision == "deny")) {
            bool merged = false;
            for (auto& existing : permission_list) {
                if (existing.origin == item.origin && existing.perm_key == item.perm_key) {
                    existing.decision = item.decision;
                    existing.time = item.time;
                    existing.hit_count = std::max(existing.hit_count, item.hit_count);
                    merged = true;
                    break;
                }
            }
            if (!merged) permission_list.push_back(item);
        }
    }
    fclose(f);
}

void save_permissions() {
    ensure_dir_recursive(base_dir + "/permissions");
    FILE* f = fopen(permissions_file.c_str(), "w");
    if (!f) return;
    for (const auto& item : permission_list) {
        fprintf(f, "%s|%s|%s|%s|%d\n",
            sanitize_field(item.origin).c_str(),
            sanitize_field(item.perm_key).c_str(),
            sanitize_field(item.decision).c_str(),
            sanitize_field(item.time).c_str(),
            std::max(1, item.hit_count));
    }
    fflush(f);
    fclose(f);
}

void refresh_permission_ui() {
    if (!perm_store || !GTK_IS_LIST_STORE(perm_store)) return;
    gtk_list_store_clear(perm_store);
    for (int i = (int)permission_list.size() - 1; i >= 0; --i) {
        const auto& item = permission_list[i];
        GtkTreeIter iter;
        gtk_list_store_append(perm_store, &iter);
        std::string site_perm = item.origin + "  [" + permission_key_display(item.perm_key) + "]";
        std::string status_text = (item.decision == "allow")
            ? std::string(tr_full("允许", "允許", "Allow")) + " (" + std::to_string(std::max(1, item.hit_count)) + ")"
            : std::string(tr_full("拒绝", "拒絕", "Deny")) + " (" + std::to_string(std::max(1, item.hit_count)) + ")";
        gtk_list_store_set(perm_store, &iter,
            REC_TEXT, site_perm.c_str(),
            REC_URL, status_text.c_str(),
            REC_TIME, item.time.c_str(),
            REC_SELECTED, FALSE,
            REC_INDEX, i,
            -1);
    }
}

void set_site_permission(const std::string& origin, const std::string& perm_key, const std::string& decision, int hit_delta = 0) {
    std::string norm_origin = normalize_origin_key(origin);
    if (norm_origin.empty() || perm_key.empty()) return;
    std::string ts = now_time_string();
    bool updated = false;
    for (auto& item : permission_list) {
        if (item.origin == norm_origin && item.perm_key == perm_key) {
            item.decision = decision;
            item.time = ts;
            item.hit_count = std::max(1, item.hit_count + hit_delta);
            updated = true;
            break;
        }
    }
    if (!updated) {
        permission_list.push_back({norm_origin, perm_key, decision, ts, std::max(1, 1 + hit_delta)});
    }
    save_permissions();
    refresh_permission_ui();
}

static std::string describe_permission_request(const std::string& key) {
    if (key == "notifications") return tr_full("向您发送桌面通知", "向您發送桌面通知", "show notifications");
    if (key == "drm") return tr_full("播放受保护的媒体内容 (DRM)", "播放受保護的媒體內容 (DRM)", "play protected media content (DRM)");
    if (key == "pointer_lock") return tr_full("锁定鼠标指针", "鎖定滑鼠指標", "lock your mouse pointer");
    if (key == "clipboard") return tr_full("读取或写入您的剪贴板", "讀取或寫入您的剪貼簿", "access your clipboard");
    if (key == "storage_access") return tr_full("访问跨站存储数据 (Cookies)", "存取跨站儲存資料 (Cookies)", "access cross-site storage (Cookies)");
    return "";
}

struct PendingPermRequest {
    WebKitPermissionRequest* request;
    std::string origin;
    std::string perm_key;
    std::string site_display;
    std::string perm_desc;
};
static std::vector<PendingPermRequest> pending_perm_queue;

static void show_next_permission_overlay() {
    if (!perm_overlay_card || pending_perm_queue.empty()) {
        if (perm_overlay_card) gtk_widget_hide(perm_overlay_card);
        return;
    }
    const auto& cur = pending_perm_queue.front();
    if (perm_overlay_title) {
        gtk_label_set_text(GTK_LABEL(perm_overlay_title), tr_full("网站权限请求", "網站權限請求", "Website Permission Request"));
    }
    if (perm_overlay_msg) {
        std::string msg = cur.site_display + "\n" + tr_full("请求权限：", "請求權限：", "Requests permission to: ") + cur.perm_desc;
        gtk_label_set_text(GTK_LABEL(perm_overlay_msg), msg.c_str());
    }
    if (perm_overlay_remember) {
        gtk_button_set_label(GTK_BUTTON(perm_overlay_remember), tr_full("记住此网站的决定", "記住此網站的決定", "Remember this decision for this site"));
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(perm_overlay_remember), TRUE);
    }
    gtk_widget_show(perm_overlay_card);
}

static void resolve_current_permission_overlay(bool allowed) {
    if (pending_perm_queue.empty()) {
        if (perm_overlay_card) gtk_widget_hide(perm_overlay_card);
        return;
    }
    PendingPermRequest cur = pending_perm_queue.front();
    pending_perm_queue.erase(pending_perm_queue.begin());

    const bool remember = perm_overlay_remember && GTK_IS_TOGGLE_BUTTON(perm_overlay_remember)
        ? gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(perm_overlay_remember))
        : false;

    if (cur.request) {
        if (allowed) {
            webkit_permission_request_allow(cur.request);
            update_status_text(tr_full("已允许网站权限", "已允許網站權限", "Permission allowed"), TRUE);
        } else {
            webkit_permission_request_deny(cur.request);
            update_status_text(tr_full("已拒绝网站权限", "已拒絕網站權限", "Permission denied"), TRUE);
        }
        g_object_unref(cur.request);
    }
    if (remember && !cur.origin.empty()) {
        set_site_permission(cur.origin, cur.perm_key, allowed ? "allow" : "deny");
    }
    show_next_permission_overlay();
}

gboolean on_permission_request(WebKitWebView* web_view, WebKitPermissionRequest* request, gpointer) {
    if (!request || !WEBKIT_IS_PERMISSION_REQUEST(request)) return FALSE;

    std::string perm_key = permission_key_from_request(request);
    if (perm_key.empty()) return FALSE;

    const gchar* raw_uri = web_view ? webkit_web_view_get_uri(web_view) : nullptr;
    std::string origin = get_origin_from_uri(raw_uri);

    std::string norm_origin = normalize_origin_key(origin);
    if (!norm_origin.empty()) {
        for (auto& item : permission_list) {
            if (item.origin == norm_origin && item.perm_key == perm_key) {
                item.hit_count = std::max(1, item.hit_count + 1);
                item.time = now_time_string();
                save_permissions();
                refresh_permission_ui();
                if (item.decision == "allow") {
                    webkit_permission_request_allow(request);
                } else {
                    webkit_permission_request_deny(request);
                }
                return TRUE;
            }
        }
    }

    if (permission_policy == "deny") {
        webkit_permission_request_deny(request);
        if (!norm_origin.empty()) {
            set_site_permission(norm_origin, perm_key, "deny", 0);
        }
        return TRUE;
    }

    std::string site = !origin.empty() ? origin : ((raw_uri && *raw_uri) ? raw_uri : tr_full("当前网页", "目前網頁", "This website"));
    if (site.size() > 72) site = site.substr(0, 69) + "...";
    std::string perm_desc = describe_permission_request(perm_key);

    pending_perm_queue.push_back({WEBKIT_PERMISSION_REQUEST(g_object_ref(request)), origin, perm_key, site, perm_desc});
    if (pending_perm_queue.size() == 1) {
        show_next_permission_overlay();
    }
    return TRUE;
}

static bool home_bg_is_dark_for_mode(const std::string& mode) {
    if (mode == "light") return false;
    if (mode == "dark") return true;
    return ui_theme == "dark"; // default (auto) or custom
}

static bool home_bg_is_dark() {
    return home_bg_is_dark_for_mode(home_bg_mode);
}

static void draw_home_background(cairo_t* cr, int w, int h, const std::string& mode, GdkPixbuf* pb) {
    if (w <= 0 || h <= 0) return;

    if (mode == "custom" && pb) {
        int pw = gdk_pixbuf_get_width(pb);
        int ph = gdk_pixbuf_get_height(pb);
        if (pw > 0 && ph > 0) {
            cairo_save(cr);
            cairo_scale(cr, (double)w / (double)pw, (double)h / (double)ph);
            gdk_cairo_set_source_pixbuf(cr, pb, 0, 0);
            cairo_pattern_set_filter(cairo_get_source(cr), CAIRO_FILTER_BILINEAR);
            cairo_paint(cr);
            cairo_restore(cr);
            return;
        }
    }

    double r1 = 0.976, g1 = 0.976, b1 = 0.984;
    double r2 = 0.941, g2 = 0.941, b2 = 0.961;
    if (mode == "dark" || (mode != "light" && ui_theme == "dark")) {
        r1 = 0.145; g1 = 0.141; b1 = 0.188; r2 = 0.090; g2 = 0.086; b2 = 0.110;
    }

    cairo_pattern_t* pat = cairo_pattern_create_linear(0, 0, w, h);
    cairo_pattern_add_color_stop_rgb(pat, 0.0, r1, g1, b1);
    cairo_pattern_add_color_stop_rgb(pat, 1.0, r2, g2, b2);
    cairo_set_source(cr, pat);
    cairo_paint(cr);
    cairo_pattern_destroy(pat);
}

static gboolean on_home_bg_draw(GtkWidget* widget, cairo_t* cr, gpointer data) {
    GtkWidget* home_page = GTK_WIDGET(data);
    const int w = gtk_widget_get_allocated_width(widget);
    const int h = gtk_widget_get_allocated_height(widget);
    if (w <= 0 || h <= 0) return FALSE;

    if (home_bg_mode == "custom" && home_page) {
        GdkPixbuf* pb = static_cast<GdkPixbuf*>(g_object_get_data(G_OBJECT(home_page), "wb_home_wp_pixbuf"));
        if (pb) {
            cairo_surface_t* cached_surf = static_cast<cairo_surface_t*>(g_object_get_data(G_OBJECT(home_page), "wb_home_wp_scaled_surf"));
            int cw = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(home_page), "wb_home_wp_scaled_w"));
            int ch = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(home_page), "wb_home_wp_scaled_h"));
            if (!cached_surf || cw != w || ch != h) {
                cairo_surface_t* new_surf = cairo_image_surface_create(CAIRO_FORMAT_RGB24, w, h);
                cairo_t* scr = cairo_create(new_surf);
                draw_home_background(scr, w, h, "custom", pb);
                cairo_destroy(scr);
                g_object_set_data_full(G_OBJECT(home_page), "wb_home_wp_scaled_surf", new_surf, (GDestroyNotify)cairo_surface_destroy);
                g_object_set_data(G_OBJECT(home_page), "wb_home_wp_scaled_w", GINT_TO_POINTER(w));
                g_object_set_data(G_OBJECT(home_page), "wb_home_wp_scaled_h", GINT_TO_POINTER(h));
                cached_surf = new_surf;
            }
            cairo_set_source_surface(cr, cached_surf, 0, 0);
            cairo_paint(cr);
            return FALSE;
        }
    }

    draw_home_background(cr, w, h, home_bg_mode, nullptr);
    return FALSE;
}

static void sync_home_wp_controls(bool force_reload = false) {
    const gchar* cur_bg = pref_home_bg_combo ? gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_home_bg_combo)) : nullptr;
    bool is_custom = (cur_bg && strcmp(cur_bg, "custom") == 0);
    bool has_wp = !pref_pending_wallpaper_file.empty();
    if (is_custom && has_wp) {
        if (force_reload || !pref_home_preview_pixbuf || pref_home_preview_loaded_file != pref_pending_wallpaper_file) {
            if (pref_home_preview_pixbuf) {
                g_object_unref(pref_home_preview_pixbuf);
                pref_home_preview_pixbuf = nullptr;
            }
            std::string wp_path = base_dir + "/home/" + pref_pending_wallpaper_file;
            if (g_file_test(wp_path.c_str(), G_FILE_TEST_EXISTS)) {
                pref_home_preview_pixbuf = gdk_pixbuf_new_from_file_at_scale(wp_path.c_str(), 260, 146, FALSE, NULL);
                pref_home_preview_loaded_file = pref_pending_wallpaper_file;
            } else {
                has_wp = false;
                pref_pending_wallpaper_file.clear();
                pref_home_preview_loaded_file.clear();
            }
        }
    } else if (!has_wp && pref_home_preview_pixbuf) {
        g_object_unref(pref_home_preview_pixbuf);
        pref_home_preview_pixbuf = nullptr;
        pref_home_preview_loaded_file.clear();
    }
    if (pref_home_wp_title_lbl) gtk_widget_set_visible(pref_home_wp_title_lbl, is_custom);
    if (pref_home_wp_row) gtk_widget_set_visible(pref_home_wp_row, is_custom);
    if (pref_home_wp_btn) gtk_widget_set_visible(pref_home_wp_btn, is_custom && !has_wp);
    if (pref_home_wp_label) {
        gtk_label_set_text(GTK_LABEL(pref_home_wp_label), has_wp ? pref_pending_wallpaper_file.c_str() : "");
        gtk_widget_set_visible(pref_home_wp_label, is_custom && has_wp);
    }
    if (pref_home_wp_del_btn) gtk_widget_set_visible(pref_home_wp_del_btn, is_custom && has_wp);
    if (pref_home_preview_da) gtk_widget_queue_draw(pref_home_preview_da);
}

static gboolean on_home_preview_draw(GtkWidget* widget, cairo_t* cr, gpointer) {
    const int w = gtk_widget_get_allocated_width(widget);
    const int h = gtk_widget_get_allocated_height(widget);
    if (w <= 0 || h <= 0) return FALSE;

    const gchar* cur_bg = pref_home_bg_combo ? gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_home_bg_combo)) : nullptr;
    std::string mode = cur_bg ? cur_bg : home_bg_mode;

    // Rounded preview clip
    double rad = 8.0;
    cairo_new_sub_path(cr);
    cairo_arc(cr, w - rad, rad, rad, -M_PI / 2, 0);
    cairo_arc(cr, w - rad, h - rad, rad, 0, M_PI / 2);
    cairo_arc(cr, rad, h - rad, rad, M_PI / 2, M_PI);
    cairo_arc(cr, rad, rad, rad, M_PI, 3 * M_PI / 2);
    cairo_close_path(cr);
    cairo_save(cr);
    cairo_clip(cr);

    draw_home_background(cr, w, h, mode, pref_home_preview_pixbuf);

    // Mini mockup of WebBrowser title + search box
    bool dark_bg = home_bg_is_dark_for_mode(mode);
    cairo_set_source_rgba(cr, dark_bg ? 0.98 : 0.10, dark_bg ? 0.98 : 0.10, dark_bg ? 0.99 : 0.12, 0.90);
    cairo_arc(cr, w * 0.5 - 38, h * 0.36, 7.0, 0, 2 * M_PI);
    cairo_fill(cr);
    cairo_rectangle(cr, w * 0.5 - 24, h * 0.36 - 4, 58, 8);
    cairo_fill(cr);

    double op = pref_home_opacity_scale ? gtk_range_get_value(GTK_RANGE(pref_home_opacity_scale)) : home_search_opacity;
    double alpha = std::max(0.10, std::min(1.0, op / 100.0));
    if (ui_theme == "dark") cairo_set_source_rgba(cr, 0.17, 0.165, 0.20, alpha);
    else cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, alpha);
    double bw = w * 0.62, bh = 18.0;
    double bx = (w - bw) * 0.5, by = h * 0.52;
    cairo_rectangle(cr, bx, by, bw, bh);
    cairo_fill(cr);

    cairo_restore(cr);

    cairo_set_source_rgba(cr, 0.5, 0.5, 0.55, 0.45);
    cairo_set_line_width(cr, 1.0);
    cairo_new_sub_path(cr);
    cairo_arc(cr, w - rad, rad, rad, -M_PI / 2, 0);
    cairo_arc(cr, w - rad, h - rad, rad, 0, M_PI / 2);
    cairo_arc(cr, rad, h - rad, rad, M_PI / 2, M_PI);
    cairo_arc(cr, rad, rad, rad, M_PI, 3 * M_PI / 2);
    cairo_close_path(cr);
    cairo_stroke(cr);
    return FALSE;
}

void refresh_home_page_ui(GtkWidget* home_page) {
    if (!home_page || !GTK_IS_OVERLAY(home_page)) return;
    if (strcmp(get_page_type(home_page), "home") != 0) return;

    // Reload wallpaper pixbuf if custom
    GdkPixbuf* wp_pb = nullptr;
    if (home_bg_mode == "custom" && !home_wallpaper_file.empty()) {
        std::string full_wp = base_dir + "/home/" + home_wallpaper_file;
        if (g_file_test(full_wp.c_str(), G_FILE_TEST_EXISTS)) {
            wp_pb = gdk_pixbuf_new_from_file(full_wp.c_str(), NULL);
        }
    }
    g_object_set_data_full(G_OBJECT(home_page), "wb_home_wp_pixbuf", wp_pb, wp_pb ? g_object_unref : NULL);
    g_object_set_data(G_OBJECT(home_page), "wb_home_wp_scaled_surf", nullptr);

    GtkWidget* bg_da = static_cast<GtkWidget*>(g_object_get_data(G_OBJECT(home_page), "wb_home_bg_da"));
    if (bg_da) gtk_widget_queue_draw(bg_da);

    GtkWidget* brand_lbl = static_cast<GtkWidget*>(g_object_get_data(G_OBJECT(home_page), "wb_home_brand_lbl"));
    if (brand_lbl) {
        GtkCssProvider* lp = gtk_css_provider_new();
        const char* txt_color = home_bg_is_dark() ? "#fbfbfe" : "#15141a";
        const char* shadow = "";
        std::string lcss = std::string("label { font-size: 30px; font-weight: bold; color: ") + txt_color + "; " + shadow + " }";
        gtk_css_provider_load_from_data(lp, lcss.c_str(), -1, NULL);
        GtkCssProvider* old_lp = static_cast<GtkCssProvider*>(g_object_get_data(G_OBJECT(brand_lbl), "wb_home_css"));
        if (old_lp) gtk_style_context_remove_provider(gtk_widget_get_style_context(brand_lbl), GTK_STYLE_PROVIDER(old_lp));
        gtk_style_context_add_provider(gtk_widget_get_style_context(brand_lbl), GTK_STYLE_PROVIDER(lp), GTK_STYLE_PROVIDER_PRIORITY_USER);
        g_object_set_data_full(G_OBJECT(brand_lbl), "wb_home_css", lp, g_object_unref);
    }

    GtkWidget* home_entry = static_cast<GtkWidget*>(g_object_get_data(G_OBJECT(home_page), "wb_home_entry"));
    if (home_entry && GTK_IS_ENTRY(home_entry)) {
        gtk_entry_set_placeholder_text(GTK_ENTRY(home_entry),
            has_search_engine()
                ? tr_full("搜索或输入网址", "搜尋或輸入網址", "Search or enter address")
                : tr_full("输入完整网址", "輸入完整網址", "Enter full URL"));

        double alpha = std::max(0.10, std::min(1.0, home_search_opacity / 100.0));
        char css_buf[512];
        if (ui_theme == "dark") {
            snprintf(css_buf, sizeof(css_buf),
                "entry { background-image: none; background-color: rgba(43, 42, 51, %.2f); color: #fbfbfe; border: 1px solid rgba(255, 255, 255, 0.20); border-radius: 12px; padding: 11px 16px; font-size: 15px; }"
                "entry:focus { border-color: #00ddff; }", alpha);
        } else {
            snprintf(css_buf, sizeof(css_buf),
                "entry { background-image: none; background-color: rgba(255, 255, 255, %.2f); color: #15141a; border: 1px solid rgba(0, 0, 0, 0.16); border-radius: 12px; padding: 11px 16px; font-size: 15px; }"
                "entry:focus { border-color: #0060df; }", alpha);
        }
        GtkCssProvider* ep = gtk_css_provider_new();
        gtk_css_provider_load_from_data(ep, css_buf, -1, NULL);
        GtkCssProvider* old_ep = static_cast<GtkCssProvider*>(g_object_get_data(G_OBJECT(home_entry), "wb_home_css"));
        if (old_ep) gtk_style_context_remove_provider(gtk_widget_get_style_context(home_entry), GTK_STYLE_PROVIDER(old_ep));
        gtk_style_context_add_provider(gtk_widget_get_style_context(home_entry), GTK_STYLE_PROVIDER(ep), GTK_STYLE_PROVIDER_PRIORITY_USER);
        g_object_set_data_full(G_OBJECT(home_entry), "wb_home_css", ep, g_object_unref);
    }

    GtkWidget* bm_flow = static_cast<GtkWidget*>(g_object_get_data(G_OBJECT(home_page), "wb_home_bm_flow"));
    if (bm_flow && GTK_IS_FLOW_BOX(bm_flow)) {
        GList* children = gtk_container_get_children(GTK_CONTAINER(bm_flow));
        for (GList* l = children; l != nullptr; l = l->next) {
            gtk_widget_destroy(GTK_WIDGET(l->data));
        }
        g_list_free(children);

        if (!home_show_bookmarks || bookmark_list.empty()) {
            gtk_widget_hide(bm_flow);
        } else {
            double alpha = std::max(0.15, std::min(1.0, home_search_opacity / 100.0));
            char bcss_buf[384];
            if (ui_theme == "dark") {
                snprintf(bcss_buf, sizeof(bcss_buf),
                    "button { background-image: none; background-color: rgba(43, 42, 51, %.2f); color: #fbfbfe; border: 1px solid rgba(255,255,255,0.14); border-radius: 10px; padding: 6px 12px; }"
                    "button:hover { background-color: rgba(66, 65, 77, %.2f); }", alpha, std::min(1.0, alpha + 0.12));
            } else {
                snprintf(bcss_buf, sizeof(bcss_buf),
                    "button { background-image: none; background-color: rgba(255, 255, 255, %.2f); color: #15141a; border: 1px solid rgba(0,0,0,0.12); border-radius: 10px; padding: 6px 12px; }"
                    "button:hover { background-color: rgba(240, 240, 244, %.2f); }", alpha, std::min(1.0, alpha + 0.12));
            }

            int shown = 0;
            for (int i = (int)bookmark_list.size() - 1; i >= 0 && shown < 12; --i, ++shown) {
                const auto& bm = bookmark_list[i];
                GtkWidget* b = gtk_button_new();
                gtk_widget_set_can_focus(b, FALSE);
                gtk_widget_set_tooltip_text(b, bm.url.c_str());

                GtkCssProvider* bp = gtk_css_provider_new();
                gtk_css_provider_load_from_data(bp, bcss_buf, -1, NULL);
                gtk_style_context_add_provider(gtk_widget_get_style_context(b), GTK_STYLE_PROVIDER(bp), GTK_STYLE_PROVIDER_PRIORITY_USER);
                g_object_unref(bp);

                GtkWidget* hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
                gtk_box_pack_start(GTK_BOX(hbox), create_vector_icon(ICON_STAR_FILLED, 14), FALSE, FALSE, 0);
                std::string t = bm.title.empty() ? bm.url : bm.title;
                GtkWidget* lbl = gtk_label_new(t.c_str());
                gtk_label_set_ellipsize(GTK_LABEL(lbl), PANGO_ELLIPSIZE_END);
                gtk_label_set_max_width_chars(GTK_LABEL(lbl), 14);
                gtk_box_pack_start(GTK_BOX(hbox), lbl, FALSE, FALSE, 0);
                gtk_container_add(GTK_CONTAINER(b), hbox);

                std::string* url_copy = new std::string(bm.url);
                g_signal_connect_data(b, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
                    std::string* u = static_cast<std::string*>(data);
                    if (u && !u->empty()) navigate_in_current_or_new_tab(u->c_str());
                }), url_copy, +[](gpointer data, GClosure*) {
                    delete static_cast<std::string*>(data);
                }, (GConnectFlags)0);

                gtk_widget_show_all(b);
                gtk_flow_box_insert(GTK_FLOW_BOX(bm_flow), b, -1);
            }
            gtk_widget_show(bm_flow);
        }
    }

    GtkWidget* set_btn = static_cast<GtkWidget*>(g_object_get_data(G_OBJECT(home_page), "wb_home_settings_btn"));
    if (set_btn) {
        gtk_widget_set_tooltip_text(set_btn, tr_full("主页设置", "主頁設定", "Home Settings"));
    }
}

void refresh_all_home_tabs() {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return;
    const int n = gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook));
    for (int i = 0; i < n; ++i) {
        GtkWidget* page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), i);
        if (page && strcmp(get_page_type(page), "home") == 0) {
            refresh_home_page_ui(page);
        }
    }
}

static GtkWidget* create_web_tab_vbox(const char* url) {
    GtkWidget* webview = GTK_WIDGET(g_object_new(
        WEBKIT_TYPE_WEB_VIEW,
        "web-context", web_context,
        "user-content-manager", user_content_manager,
        NULL));
    gtk_widget_set_hexpand(webview, TRUE);
    gtk_widget_set_vexpand(webview, TRUE);
    gtk_widget_set_can_focus(webview, TRUE);
    gtk_widget_add_events(webview, GDK_BUTTON_PRESS_MASK);

    apply_settings_to_webview(WEBKIT_WEB_VIEW(webview));

    g_signal_connect(webview, "permission-request", G_CALLBACK(on_permission_request), NULL);
    g_signal_connect(webview, "enter-fullscreen", G_CALLBACK(+[](WebKitWebView*, gpointer) -> gboolean {
        if (tab_strip_scroll) gtk_widget_hide(tab_strip_scroll);
        if (nav_toolbar) gtk_widget_hide(nav_toolbar);
        if (main_window) gtk_window_fullscreen(GTK_WINDOW(main_window));
        return FALSE;
    }), NULL);
    g_signal_connect(webview, "leave-fullscreen", G_CALLBACK(+[](WebKitWebView*, gpointer) -> gboolean {
        if (main_window) gtk_window_unfullscreen(GTK_WINDOW(main_window));
        if (tab_strip_scroll) gtk_widget_show(tab_strip_scroll);
        if (nav_toolbar) gtk_widget_show(nav_toolbar);
        return FALSE;
    }), NULL);
    g_signal_connect(webview, "load-changed", G_CALLBACK(on_load_changed), NULL);
    g_signal_connect(webview, "load-failed", G_CALLBACK(on_load_failed), NULL);
    g_signal_connect(webview, "web-process-terminated", G_CALLBACK(on_web_process_terminated), NULL);
    g_signal_connect(webview, "notify::estimated-load-progress", G_CALLBACK(on_progress_changed), NULL);
    g_signal_connect(webview, "notify::is-loading", G_CALLBACK(on_is_loading_changed), NULL);
    g_signal_connect(webview, "decide-policy", G_CALLBACK(on_decide_policy), NULL);
    g_signal_connect(webview, "context-menu", G_CALLBACK(on_webview_context_menu), NULL);
    g_signal_connect(webview, "resource-load-started", G_CALLBACK(on_webview_resource_load_started), NULL);

    g_signal_connect(webview, "notify::title", G_CALLBACK(+[](GtkWidget*, GParamSpec*, gpointer){
        sync_tab_bar();
    }), NULL);
    WebKitBackForwardList* bf_list = webkit_web_view_get_back_forward_list(WEBKIT_WEB_VIEW(webview));
    if (bf_list) {
        g_signal_connect(bf_list, "changed", G_CALLBACK(+[](WebKitBackForwardList*, WebKitBackForwardListItem*, GList*, gpointer) {
            update_navigation_state();
        }), NULL);
    }
    g_signal_connect(webview, "notify::favicon", G_CALLBACK(+[](GtkWidget*, GParamSpec*, gpointer){
        sync_tab_bar();
    }), NULL);

    GtkWidget* vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    g_object_set_data(G_OBJECT(vbox), "wb_page_type", (gpointer)"web");
    gtk_box_pack_start(GTK_BOX(vbox), webview, TRUE, TRUE, 0);
    gtk_widget_show_all(vbox);

    std::string target_url = (url && *url) ? url : "about:blank";
    webkit_web_view_load_uri(WEBKIT_WEB_VIEW(webview), target_url.c_str());
    return vbox;
}

static void replace_home_tab_with_web(GtkWidget* home_page, const char* url) {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook) || !home_page) return;
    gint idx = gtk_notebook_page_num(GTK_NOTEBOOK(notebook), home_page);
    if (idx < 0) {
        add_tab(url);
        return;
    }
    GtkWidget* vbox = create_web_tab_vbox(url);
    gint new_idx = gtk_notebook_insert_page(GTK_NOTEBOOK(notebook), vbox, NULL, idx);
    gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), new_idx);
    gtk_notebook_remove_page(GTK_NOTEBOOK(notebook), new_idx + 1);
    sync_tab_bar();
    update_navigation_state();
}

void add_home_tab() {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return;

    GtkWidget* home_overlay = gtk_overlay_new();
    g_object_set_data(G_OBJECT(home_overlay), "wb_page_type", (gpointer)"home");
    gtk_widget_set_hexpand(home_overlay, TRUE);
    gtk_widget_set_vexpand(home_overlay, TRUE);

    GtkWidget* bg_da = gtk_drawing_area_new();
    gtk_widget_set_hexpand(bg_da, TRUE);
    gtk_widget_set_vexpand(bg_da, TRUE);
    g_signal_connect(bg_da, "draw", G_CALLBACK(on_home_bg_draw), home_overlay);
    gtk_container_add(GTK_CONTAINER(home_overlay), bg_da);
    g_object_set_data(G_OBJECT(home_overlay), "wb_home_bg_da", bg_da);

    GtkWidget* center_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_widget_set_halign(center_box, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(center_box, GTK_ALIGN_CENTER);
    gtk_container_set_border_width(GTK_CONTAINER(center_box), 24);

    // Logo + WebBrowser
    GtkWidget* brand_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_halign(brand_row, GTK_ALIGN_CENTER);
    GdkPixbuf* logo_pb = get_cached_app_icon(52);
    if (logo_pb) {
        GtkWidget* logo_img = gtk_image_new_from_pixbuf(logo_pb);
        gtk_box_pack_start(GTK_BOX(brand_row), logo_img, FALSE, FALSE, 0);
    } else {
        gtk_box_pack_start(GTK_BOX(brand_row), create_vector_icon(ICON_APP_LOGO, 52), FALSE, FALSE, 0);
    }
    GtkWidget* brand_lbl = gtk_label_new("WebBrowser");
    g_object_set_data(G_OBJECT(home_overlay), "wb_home_brand_lbl", brand_lbl);
    gtk_box_pack_start(GTK_BOX(brand_row), brand_lbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(center_box), brand_row, FALSE, FALSE, 0);

    // Search / URL input box
    GtkWidget* home_entry = gtk_entry_new();
    gtk_widget_set_size_request(home_entry, 460, -1);
    gtk_widget_set_halign(home_entry, GTK_ALIGN_CENTER);
    g_object_set_data(G_OBJECT(home_overlay), "wb_home_entry", home_entry);
    g_signal_connect(home_entry, "populate-popup", G_CALLBACK(on_url_entry_populate_popup), NULL);
    g_signal_connect(home_entry, "activate", G_CALLBACK(+[](GtkWidget* e, gpointer) {
        std::string raw = trim_whitespace(gtk_entry_get_text(GTK_ENTRY(e)));
        if (raw.empty()) return;
        std::string target = resolve_input(raw.c_str());
        if (target.empty()) {
            update_status_text(tr_full("无搜索引擎，请输入完整网址", "無搜尋引擎，請輸入完整網址", "No search engine; enter full URL"), TRUE);
            return;
        }
        navigate_in_current_or_new_tab(target.c_str());
    }), NULL);
    gtk_box_pack_start(GTK_BOX(center_box), home_entry, FALSE, FALSE, 0);

    // Bookmarks flowbox below search box
    GtkWidget* bm_flow = gtk_flow_box_new();
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(bm_flow), GTK_SELECTION_NONE);
    gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(bm_flow), 4);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(bm_flow), 8);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(bm_flow), 8);
    gtk_widget_set_halign(bm_flow, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(bm_flow, 520, -1);
    gtk_widget_set_no_show_all(bm_flow, TRUE);
    g_object_set_data(G_OBJECT(home_overlay), "wb_home_bm_flow", bm_flow);
    gtk_box_pack_start(GTK_BOX(center_box), bm_flow, FALSE, FALSE, 0);

    gtk_overlay_add_overlay(GTK_OVERLAY(home_overlay), center_box);

    // Bottom-right Settings button
    GtkWidget* set_btn = gtk_button_new();
    gtk_container_add(GTK_CONTAINER(set_btn), create_vector_icon(ICON_SETTINGS, 20));
    gtk_widget_set_can_focus(set_btn, FALSE);
    gtk_widget_set_halign(set_btn, GTK_ALIGN_END);
    gtk_widget_set_valign(set_btn, GTK_ALIGN_END);
    gtk_widget_set_margin_end(set_btn, 18);
    gtk_widget_set_margin_bottom(set_btn, 18);
    g_object_set_data(G_OBJECT(home_overlay), "wb_home_settings_btn", set_btn);
    g_signal_connect(set_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        open_preferences_tab("home");
    }), NULL);
    gtk_overlay_add_overlay(GTK_OVERLAY(home_overlay), set_btn);

    gtk_widget_show_all(home_overlay);
    refresh_home_page_ui(home_overlay);

    int page = gtk_notebook_append_page(GTK_NOTEBOOK(notebook), home_overlay, NULL);
    gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), page);
}

void add_tab(const char* url) {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook) || !web_context) return;
    if (!url || !*url) {
        add_home_tab();
        return;
    }
    GtkWidget* vbox = create_web_tab_vbox(url);
    int page = gtk_notebook_append_page(GTK_NOTEBOOK(notebook), vbox, NULL);
    gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), page);
}

static std::string get_pref_ad_buffer_text() {
    if (!pref_ad_buf || !GTK_IS_TEXT_BUFFER(pref_ad_buf)) return adblock_rules_text;
    GtkTextIter start, end;
    gtk_text_buffer_get_bounds(pref_ad_buf, &start, &end);
    gchar* txt = gtk_text_buffer_get_text(pref_ad_buf, &start, &end, FALSE);
    std::string res = txt ? txt : "";
    g_free(txt);
    return res;
}

static gboolean on_combo_ignore_scroll(GtkWidget* widget, GdkEventScroll*, gpointer) {
    g_signal_stop_emission_by_name(widget, "scroll-event");
    return FALSE;
}

void update_pref_action_bars_visibility() {
    if (pref_gen_action_bar) {
        bool dirty = false;
        if (pref_theme_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_theme_combo));
            if (id && ui_theme != id) dirty = true;
        }
        if (pref_lang_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_lang_combo));
            if (id && ui_language != id) dirty = true;
        }
        if (pref_zoom_scale) {
            double val = gtk_range_get_value(GTK_RANGE(pref_zoom_scale));
            if (std::lround(val) != std::lround(page_zoom_percent)) dirty = true;
        }
        if (pref_download_dir_entry && trim_whitespace(gtk_entry_get_text(GTK_ENTRY(pref_download_dir_entry))) != download_dir) dirty = true;
        gtk_widget_set_visible(pref_gen_action_bar, dirty);
    }
    if (pref_home_action_bar) {
        bool dirty = false;
        if (pref_home_bg_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_home_bg_combo));
            if (id && home_bg_mode != id) dirty = true;
        }
        if (pref_pending_wallpaper_file != home_wallpaper_file) dirty = true;
        if (pref_home_opacity_scale) {
            double val = gtk_range_get_value(GTK_RANGE(pref_home_opacity_scale));
            if (std::lround(val) != std::lround(home_search_opacity)) dirty = true;
        }
        if (pref_home_bookmarks_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_home_bookmarks_check)) != home_show_bookmarks) dirty = true;
        gtk_widget_set_visible(pref_home_action_bar, dirty);
    }
    if (pref_srch_action_bar) {
        bool dirty = false;
        if (pref_search_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_search_combo));
            if (id && search_engine != id) dirty = true;
        }
        gtk_widget_set_visible(pref_srch_action_bar, dirty);
    }
    if (pref_priv_action_bar) {
        bool dirty = false;
        if (pref_cookie_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_cookie_combo));
            if (id && cookie_policy != id) dirty = true;
        }
        if (pref_perm_policy_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_perm_policy_combo));
            if (id && permission_policy != id) dirty = true;
        }
        if (pref_media_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_media_check)) != media_requires_gesture) dirty = true;
        if (pref_tls_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_tls_check)) != ignore_tls_errors) dirty = true;
        if (pref_ad_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_ad_check)) != adblock_enabled) dirty = true;
        if (pref_ad_buf && get_pref_ad_buffer_text() != adblock_rules_text) dirty = true;
        gtk_widget_set_visible(pref_priv_action_bar, dirty);
    }
    if (pref_dev_action_bar) {
        bool dirty = false;
        if (pref_js_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_js_check)) != javascript_enabled) dirty = true;
        if (pref_webgl_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_webgl_check)) != webgl_enabled) dirty = true;
        if (pref_smooth_scroll_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_smooth_scroll_check)) != smooth_scrolling_enabled) dirty = true;
        if (pref_auto_images_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_auto_images_check)) != auto_load_images) dirty = true;
        if (pref_page_cache_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_page_cache_check)) != page_cache_enabled) dirty = true;
        if (pref_webaudio_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_webaudio_check)) != webaudio_enabled) dirty = true;
        if (pref_inspector_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_inspector_check)) != developer_extras_enabled) dirty = true;
        if (pref_sniffer_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_sniffer_check)) != resource_sniffer_enabled) dirty = true;
        if (pref_auto_clear_cache_check && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_auto_clear_cache_check)) != auto_clear_cache_on_exit) dirty = true;
        gtk_widget_set_visible(pref_dev_action_bar, dirty);
    }
    pref_any_dirty =
        (pref_gen_action_bar && gtk_widget_get_visible(pref_gen_action_bar)) ||
        (pref_home_action_bar && gtk_widget_get_visible(pref_home_action_bar)) ||
        (pref_srch_action_bar && gtk_widget_get_visible(pref_srch_action_bar)) ||
        (pref_priv_action_bar && gtk_widget_get_visible(pref_priv_action_bar)) ||
        (pref_dev_action_bar && gtk_widget_get_visible(pref_dev_action_bar));
}

void reset_all_pref_drafts(bool force = false) {
    if (!force && !pref_any_dirty) return;
    pref_syncing_ui = true;
    if (pref_theme_combo) gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_theme_combo), ui_theme.c_str());
    if (pref_lang_combo) gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_lang_combo), ui_language.c_str());
    if (pref_zoom_scale) gtk_range_set_value(GTK_RANGE(pref_zoom_scale), page_zoom_percent);
    if (pref_download_dir_entry) gtk_entry_set_text(GTK_ENTRY(pref_download_dir_entry), download_dir.c_str());
    pref_pending_wallpaper_file = home_wallpaper_file;
    if (pref_home_bg_combo) {
        if (!gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_home_bg_combo), home_bg_mode.c_str())) {
            gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_home_bg_combo), "default");
        }
    }
    sync_home_wp_controls(force);
    if (pref_home_opacity_scale) gtk_range_set_value(GTK_RANGE(pref_home_opacity_scale), home_search_opacity);
    if (pref_home_bookmarks_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_home_bookmarks_check), home_show_bookmarks);
    if (pref_search_combo) {
        if (!gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_search_combo), search_engine.c_str())) {
            gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_search_combo), "");
        }
    }
    if (pref_cookie_combo) gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_cookie_combo), cookie_policy.c_str());
    if (pref_perm_policy_combo) gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_perm_policy_combo), permission_policy.c_str());
    if (pref_media_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_media_check), media_requires_gesture);
    if (pref_tls_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_tls_check), ignore_tls_errors);
    if (pref_ad_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_ad_check), adblock_enabled);
    if (pref_ad_buf) gtk_text_buffer_set_text(pref_ad_buf, adblock_rules_text.c_str(), -1);
    if (pref_js_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_js_check), javascript_enabled);
    if (pref_webgl_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_webgl_check), webgl_enabled);
    if (pref_smooth_scroll_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_smooth_scroll_check), smooth_scrolling_enabled);
    if (pref_auto_images_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_auto_images_check), auto_load_images);
    if (pref_page_cache_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_page_cache_check), page_cache_enabled);
    if (pref_webaudio_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_webaudio_check), webaudio_enabled);
    if (pref_inspector_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_inspector_check), developer_extras_enabled);
    if (pref_sniffer_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_sniffer_check), resource_sniffer_enabled);
    if (pref_auto_clear_cache_check) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_auto_clear_cache_check), auto_clear_cache_on_exit);
    pref_syncing_ui = false;
    update_pref_action_bars_visibility();
}

static GtkWidget* create_pref_action_bar(GCallback on_apply_cb) {
    GtkWidget* bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_halign(bar, GTK_ALIGN_END);
    gtk_widget_set_margin_top(bar, 6);
    GtkWidget* cancel_btn = gtk_button_new_with_label(tr_full("取消", "取消", "Cancel"));
    GtkWidget* apply_btn = gtk_button_new_with_label(tr_full("应用", "套用", "Apply"));
    gtk_widget_set_can_focus(cancel_btn, FALSE);
    gtk_widget_set_can_focus(apply_btn, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(apply_btn), "suggested-action");
    g_signal_connect(cancel_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        reset_all_pref_drafts();
    }), NULL);
    g_signal_connect(apply_btn, "clicked", on_apply_cb, NULL);
    gtk_box_pack_start(GTK_BOX(bar), cancel_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(bar), apply_btn, FALSE, FALSE, 0);
    gtk_widget_show_all(bar);
    gtk_widget_set_no_show_all(bar, TRUE);
    gtk_widget_hide(bar);
    return bar;
}

void on_switch_page(GtkNotebook* nb, GtkWidget* page, guint page_num, gpointer data) {
    is_typing = FALSE;
    const char* ptype = get_page_type(page);
    if (preferences_page && strcmp(ptype, "preferences") != 0) {
        reset_all_pref_drafts();
    }
    if (strcmp(ptype, "home") == 0) {
        if (url_entry && GTK_IS_ENTRY(url_entry)) gtk_entry_set_text(GTK_ENTRY(url_entry), "");
        if (progress_bar) gtk_widget_hide(progress_bar);
        if (status_overlay) gtk_widget_hide(status_overlay);
        sync_tab_bar((int)page_num);
        update_navigation_state(page);
        return;
    }
    if (strcmp(ptype, "preferences") == 0) {
        if (url_entry && GTK_IS_ENTRY(url_entry)) gtk_entry_set_text(GTK_ENTRY(url_entry), get_current_preferences_url());
        if (progress_bar) gtk_widget_hide(progress_bar);
        if (status_overlay) gtk_widget_hide(status_overlay);
        sync_tab_bar((int)page_num);
        update_navigation_state(page);
        return;
    }

    GtkWidget* webview = get_webview_from_page(page);
    if (webview) {
        const gchar* uri = webkit_web_view_get_uri(WEBKIT_WEB_VIEW(webview));
        if (url_entry && GTK_IS_ENTRY(url_entry))
            gtk_entry_set_text(GTK_ENTRY(url_entry), uri ? uri : "");
        apply_page_zoom(webview);

        if (webkit_web_view_is_loading(WEBKIT_WEB_VIEW(webview)) &&
            !is_webview_visually_finished(WEBKIT_WEB_VIEW(webview))) {
            double p = std::max(get_webview_max_progress(WEBKIT_WEB_VIEW(webview)),
                webkit_web_view_get_estimated_load_progress(WEBKIT_WEB_VIEW(webview)));
            gtk_widget_show(progress_bar);
            gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), p);
            update_status_text(tr_full("正在加载...", "正在載入...", "Loading..."), FALSE);
        } else {
            gtk_widget_hide(progress_bar);
            if (status_overlay) gtk_widget_hide(status_overlay);
        }
    }
    sync_tab_bar((int)page_num);
    update_navigation_state(page);
}

static void navigate_pref_history(bool forward) {
    auto& src = forward ? pref_forward_stack : pref_back_stack;
    auto& dst = forward ? pref_back_stack : pref_forward_stack;
    if (!preferences_sidebar || src.empty()) return;
    std::string target = src.back();
    src.pop_back();
    if (!pref_current_page.empty()) dst.push_back(pref_current_page);
    pref_navigating_history = true;
    open_preferences_tab(target.c_str());
    pref_navigating_history = false;
    update_navigation_state();
}

void on_back(GtkWidget*, gpointer) {
    GtkWidget* cur_page = get_current_page_widget();
    if (strcmp(get_page_type(cur_page), "preferences") == 0) {
        navigate_pref_history(false);
        return;
    }
    if (GtkWidget* wv = get_webview_from_page(cur_page)) webkit_web_view_go_back(WEBKIT_WEB_VIEW(wv));
}

void on_forward(GtkWidget*, gpointer) {
    GtkWidget* cur_page = get_current_page_widget();
    if (strcmp(get_page_type(cur_page), "preferences") == 0) {
        navigate_pref_history(true);
        return;
    }
    if (GtkWidget* wv = get_webview_from_page(cur_page)) webkit_web_view_go_forward(WEBKIT_WEB_VIEW(wv));
}

void on_refresh(GtkWidget* w, gpointer d) {
    GtkWidget* cur_page = get_current_page_widget();
    const char* ptype = get_page_type(cur_page);
    if (strcmp(ptype, "home") == 0) {
        refresh_home_page_ui(cur_page);
        update_status_text(tr_full("已刷新", "已重新整理", "Refreshed"), TRUE);
        return;
    }
    if (strcmp(ptype, "preferences") == 0) {
        read_records(history_file, history_list);
        read_records(bookmark_file, bookmark_list);
        load_permissions();
        refresh_history_ui();
        refresh_bookmark_ui();
        refresh_cookies_from_manager();
        update_status_text(tr_full("已刷新", "已重新整理", "Refreshed"), TRUE);
        return;
    }
    GtkWidget* wv = get_webview_from_page(cur_page);
    if (!wv) return;
    if (webkit_web_view_is_loading(WEBKIT_WEB_VIEW(wv)) && !is_webview_visually_finished(WEBKIT_WEB_VIEW(wv))) {
        webkit_web_view_stop_loading(WEBKIT_WEB_VIEW(wv));
    } else {
        webkit_web_view_reload(WEBKIT_WEB_VIEW(wv));
    }
}

void rebuild_search_engines_ui() {
    if (pref_search_combo && GTK_IS_COMBO_BOX_TEXT(pref_search_combo)) {
        pref_syncing_ui = true;
        gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(pref_search_combo));
        gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_search_combo), "",
            tr_full("无", "無", "None"));
        for (const auto& ce : custom_search_engines) {
            gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_search_combo), ce.id.c_str(), ce.name.c_str());
        }
        if (search_engine.empty() || !gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_search_combo), search_engine.c_str())) {
            search_engine.clear();
            gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_search_combo), "");
        }
        pref_syncing_ui = false;
        update_pref_action_bars_visibility();
    }

    if (!pref_search_list_box || !GTK_IS_BOX(pref_search_list_box)) return;
    GList* children = gtk_container_get_children(GTK_CONTAINER(pref_search_list_box));
    for (GList* l = children; l != nullptr; l = l->next) {
        gtk_widget_destroy(GTK_WIDGET(l->data));
    }
    g_list_free(children);

    auto add_engine_row = [&](const std::string& id, const std::string& name, const std::string& url, bool removable) {
        GtkWidget* row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
        gtk_widget_set_margin_top(row, 4);
        gtk_widget_set_margin_bottom(row, 4);

        GtkWidget* name_lbl = gtk_label_new(name.c_str());
        gtk_label_set_xalign(GTK_LABEL(name_lbl), 0.0f);
        gtk_widget_set_size_request(name_lbl, 130, -1);
        gtk_label_set_ellipsize(GTK_LABEL(name_lbl), PANGO_ELLIPSIZE_END);
        gtk_box_pack_start(GTK_BOX(row), name_lbl, FALSE, FALSE, 0);

        GtkWidget* url_lbl = gtk_label_new(url.c_str());
        gtk_label_set_xalign(GTK_LABEL(url_lbl), 0.0f);
        gtk_label_set_ellipsize(GTK_LABEL(url_lbl), PANGO_ELLIPSIZE_END);
        gtk_box_pack_start(GTK_BOX(row), url_lbl, TRUE, TRUE, 0);

        if (removable) {
            GtkWidget* del_btn = gtk_button_new();
            gtk_container_add(GTK_CONTAINER(del_btn), create_vector_icon(ICON_CLOSE, 12));
            gtk_button_set_relief(GTK_BUTTON(del_btn), GTK_RELIEF_NONE);
            gtk_widget_set_can_focus(del_btn, FALSE);
            gtk_style_context_add_class(gtk_widget_get_style_context(del_btn), "flat");
            gtk_widget_set_tooltip_text(del_btn, tr_full("删除此搜索引擎", "刪除此搜尋引擎", "Remove search engine"));

            std::string* id_copy = new std::string(id);
            g_signal_connect_data(del_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer data) {
                std::string* target_id = static_cast<std::string*>(data);
                if (!target_id) return;
                for (size_t i = 0; i < custom_search_engines.size(); ++i) {
                    if (custom_search_engines[i].id == *target_id) {
                        custom_search_engines.erase(custom_search_engines.begin() + i);
                        break;
                    }
                }
                save_custom_search_engines();
                if (search_engine == *target_id) {
                    search_engine.clear();
                    save_settings();
                    update_search_engine_in_all_tabs();
                }
                rebuild_search_engines_ui();
                update_status_text(tr_full("已删除自定义搜索引擎", "已刪除自訂搜尋引擎", "Custom search engine removed"), TRUE);
            }), id_copy, +[](gpointer data, GClosure*) {
                delete static_cast<std::string*>(data);
            }, (GConnectFlags)0);
            gtk_box_pack_end(GTK_BOX(row), del_btn, FALSE, FALSE, 0);
        } else {
            GtkWidget* def_lbl = gtk_label_new(tr_full("默认", "預設", "Default"));
            gtk_box_pack_end(GTK_BOX(row), def_lbl, FALSE, FALSE, 6);
        }

        gtk_box_pack_start(GTK_BOX(pref_search_list_box), row, FALSE, FALSE, 0);
    };

    if (custom_search_engines.empty()) {
        GtkWidget* empty_lbl = gtk_label_new(tr_full(
            "当前无搜索引擎，请在下方填写名称和引擎 URL 并添加。",
            "目前無搜尋引擎，請在下方填寫名稱和引擎 URL 並新增。",
            "No search engines configured. Fill in the name and URL below to add one."));
        gtk_label_set_xalign(GTK_LABEL(empty_lbl), 0.0f);
        gtk_label_set_line_wrap(GTK_LABEL(empty_lbl), TRUE);
        gtk_widget_set_opacity(empty_lbl, 0.72);
        gtk_box_pack_start(GTK_BOX(pref_search_list_box), empty_lbl, FALSE, FALSE, 4);
    } else {
        for (const auto& ce : custom_search_engines) {
            add_engine_row(ce.id, ce.name, ce.search_url, true);
        }
    }
    gtk_widget_show_all(pref_search_list_box);
}

void open_preferences_tab(const char* section_name) {
    if (!notebook || !GTK_IS_NOTEBOOK(notebook)) return;


    auto normalize_section = [](const char* sec) -> std::string {
        if (!sec || !*sec) return "general";
        return sec;
    };
    auto section_to_sidebar_index = [](const std::string& page) -> int {
        if (page == "home") return 1;
        if (page == "search") return 2;
        if (page == "privacy" || page == "history" || page == "bookmarks" || page == "cookies" || page == "permissions") return 3;
        if (page == "developer") return 4;
        if (page == "about") return 5;
        return 0;
    };
    auto switch_pref_subpage = [&](const std::string& target) {
        if (!preferences_stack) return;
        reset_all_pref_drafts();
        if (!pref_navigating_history && !pref_current_page.empty() && pref_current_page != target) {
            pref_back_stack.push_back(pref_current_page);
            pref_forward_stack.clear();
        }
        pref_current_page = target;
        if (preferences_sidebar) {
            int row_idx = section_to_sidebar_index(target);
            GtkListBoxRow* r = gtk_list_box_get_row_at_index(GTK_LIST_BOX(preferences_sidebar), row_idx);
            if (r && gtk_list_box_get_selected_row(GTK_LIST_BOX(preferences_sidebar)) != r) {
                pref_navigating_history = true;
                gtk_list_box_select_row(GTK_LIST_BOX(preferences_sidebar), r);
                pref_navigating_history = false;
            }
        }
        if (target == "history" && !pref_history_loaded) { pref_history_loaded = true; refresh_history_ui(); }
        if (target == "bookmarks" && !pref_bookmarks_loaded) { pref_bookmarks_loaded = true; refresh_bookmark_ui(); }
        if (target == "cookies" && !pref_cookies_loaded) { pref_cookies_loaded = true; refresh_cookies_from_manager(); }
        if (target == "permissions" && !pref_perms_loaded) { pref_perms_loaded = true; refresh_permission_ui(); }
        if (target == "about") {
            GtkWidget* ab = gtk_stack_get_child_by_name(GTK_STACK(preferences_stack), "about");
            if (ab && !g_object_get_data(G_OBJECT(ab), "wb_about_built")) {
                g_object_set_data(G_OBJECT(ab), "wb_about_built", GINT_TO_POINTER(1));
                GtkWidget* about_title = gtk_label_new(tr_full("关于 WebBrowser", "關於 WebBrowser", "About WebBrowser"));
                gtk_style_context_add_class(gtk_widget_get_style_context(about_title), "fx-page-title");
                gtk_label_set_xalign(GTK_LABEL(about_title), 0.0f);
                gtk_box_pack_start(GTK_BOX(ab), about_title, FALSE, FALSE, 0);

                GtkWidget* about_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
                gtk_style_context_add_class(gtk_widget_get_style_context(about_card), "fx-card");
                GtkWidget* about_header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
                GdkPixbuf* logo_pb = get_cached_app_icon(64);
                if (logo_pb) {
                    gtk_box_pack_start(GTK_BOX(about_header), gtk_image_new_from_pixbuf(logo_pb), FALSE, FALSE, 0);
                } else {
                    gtk_box_pack_start(GTK_BOX(about_header), create_vector_icon(ICON_APP_LOGO, 48), FALSE, FALSE, 0);
                }
                GtkWidget* about_name = gtk_label_new("WebBrowser");
                gtk_style_context_add_class(gtk_widget_get_style_context(about_name), "fx-page-title");
                gtk_label_set_xalign(GTK_LABEL(about_name), 0.0f);
                gtk_box_pack_start(GTK_BOX(about_header), about_name, FALSE, FALSE, 0);
                gtk_box_pack_start(GTK_BOX(about_card), about_header, FALSE, FALSE, 0);

                GtkWidget* about_lbl = gtk_label_new(NULL);
                gtk_label_set_xalign(GTK_LABEL(about_lbl), 0.0f);
                gtk_label_set_line_wrap(GTK_LABEL(about_lbl), TRUE);
                const char* markup =
                    "<b>WebBrowser</b>\n\n"
                    "由 Sakuragi Group 开发的轻量级 Web 浏览器，面向 Termux:X11 环境。\n"
                    "A lightweight web browser developed by Sakuragi Group for the Termux:X11 environment.\n\n"
                    "制作团队 / Developer: Sakuragi Group\n"
                    "Copyright © Sakuragi Group\n"
                    "项目仓库 / Repository: <a href='https://github.com/YamaiSakuragi/WebBrowser'>https://github.com/YamaiSakuragi/WebBrowser</a>\n"
                    "Telegram: <a href='https://t.me/YamaiSakuragi/'>https://t.me/YamaiSakuragi/</a>";
                gtk_label_set_markup(GTK_LABEL(about_lbl), markup);
                g_signal_connect(about_lbl, "activate-link", G_CALLBACK(+[](GtkLabel*, const gchar* uri, gpointer) -> gboolean {
                    if (uri && *uri) add_tab(uri);
                    return TRUE;
                }), NULL);
                gtk_box_pack_start(GTK_BOX(about_card), about_lbl, FALSE, FALSE, 0);
                gtk_box_pack_start(GTK_BOX(ab), about_card, FALSE, FALSE, 0);

                GtkWidget* kernel_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
                gtk_style_context_add_class(gtk_widget_get_style_context(kernel_card), "fx-card");
                GtkWidget* kernel_hdr = gtk_label_new(tr_full("浏览器内核信息", "瀏覽器核心資訊", "Browser Engine Info"));
                gtk_style_context_add_class(gtk_widget_get_style_context(kernel_hdr), "fx-section-title");
                gtk_label_set_xalign(GTK_LABEL(kernel_hdr), 0.0f);
                gtk_box_pack_start(GTK_BOX(kernel_card), kernel_hdr, FALSE, FALSE, 0);

                GtkWidget* kernel_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
                GtkIconTheme* icon_theme = gtk_icon_theme_get_default();
                GtkWidget* kernel_logo_w = nullptr;
                if (icon_theme) {
                    const char* theme_names[] = {"webkit", "web-browser", "applications-internet", NULL};
                    for (int i = 0; theme_names[i]; ++i) {
                        if (gtk_icon_theme_has_icon(icon_theme, theme_names[i])) {
                            GdkPixbuf* kpb = gtk_icon_theme_load_icon(icon_theme, theme_names[i], 48, GTK_ICON_LOOKUP_USE_BUILTIN, NULL);
                            if (kpb) {
                                kernel_logo_w = gtk_image_new_from_pixbuf(kpb);
                                g_object_unref(kpb);
                                break;
                            }
                        }
                    }
                }
                if (!kernel_logo_w) kernel_logo_w = create_vector_icon(ICON_WEBKIT_LOGO, 48);
                gtk_box_pack_start(GTK_BOX(kernel_row), kernel_logo_w, FALSE, FALSE, 0);
                WebKitSettings* tmp_ws = webkit_settings_new();
                const gchar* ua_str = tmp_ws ? webkit_settings_get_user_agent(tmp_ws) : "";
                char kbuf[1024];
                snprintf(kbuf, sizeof(kbuf),
                    "%s: WebKitGTK %u.%u.%u\n%s: GTK %u.%u.%u\nUser-Agent: %s",
                    tr_full("渲染内核", "算繪核心", "Rendering Engine"),
                    webkit_get_major_version(), webkit_get_minor_version(), webkit_get_micro_version(),
                    tr_full("界面工具包", "介面工具包", "UI Toolkit"),
                    gtk_get_major_version(), gtk_get_minor_version(), gtk_get_micro_version(),
                    ua_str ? ua_str : "");
                if (tmp_ws) g_object_unref(tmp_ws);
                GtkWidget* kernel_lbl = gtk_label_new(kbuf);
                gtk_label_set_xalign(GTK_LABEL(kernel_lbl), 0.0f);
                gtk_label_set_line_wrap(GTK_LABEL(kernel_lbl), TRUE);
                gtk_box_pack_start(GTK_BOX(kernel_row), kernel_lbl, TRUE, TRUE, 0);
                gtk_box_pack_start(GTK_BOX(kernel_card), kernel_row, FALSE, FALSE, 0);
                gtk_box_pack_start(GTK_BOX(ab), kernel_card, FALSE, FALSE, 0);
                gtk_widget_show_all(ab);
            }
        }
        gtk_stack_set_visible_child_name(GTK_STACK(preferences_stack), target.c_str());
        if (pref_right_scroll && GTK_IS_SCROLLED_WINDOW(pref_right_scroll)) {
            GtkAdjustment* vadj = gtk_scrolled_window_get_vadjustment(GTK_SCROLLED_WINDOW(pref_right_scroll));
            if (vadj) gtk_adjustment_set_value(vadj, 0.0);
        }
        const bool is_data = (target == "history" || target == "bookmarks" || target == "cookies" || target == "permissions");
        if (pref_data_toolbar) gtk_widget_set_visible(pref_data_toolbar, is_data);
        set_record_multi_mode(false);
        if (url_entry && GTK_IS_ENTRY(url_entry) && get_current_page_widget() == preferences_page) {
            gtk_entry_set_text(GTK_ENTRY(url_entry), get_current_preferences_url());
        }
        sync_tab_bar();
        update_navigation_state();
    };

    if (preferences_page) {
        gint idx = gtk_notebook_page_num(GTK_NOTEBOOK(notebook), preferences_page);
        if (idx >= 0) {
            gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), idx);
            if (section_name) {
                switch_pref_subpage(normalize_section(section_name));
            }
            return;
        }
    }

    pref_back_stack.clear();
    pref_forward_stack.clear();
    pref_current_page = "general";
    pref_navigating_history = false;

    preferences_page = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    g_object_set_data(G_OBJECT(preferences_page), "wb_page_type", (gpointer)"preferences");

    // 左侧分类边栏（常规、搜索、隐私与安全、高级、关于 WebBrowser）
    preferences_sidebar = gtk_list_box_new();
    gtk_widget_set_size_request(preferences_sidebar, 195, -1);
    gtk_style_context_add_class(gtk_widget_get_style_context(preferences_sidebar), "fx-sidebar");
    const char* cats[] = {
        tr_full("常规", "一般", "General"),
        tr_full("主页", "主頁", "Home"),
        tr_full("搜索", "搜尋", "Search"),
        tr_full("隐私与安全", "隱私與安全", "Privacy & Security"),
        tr_full("高级", "進階", "Advanced"),
        tr_full("关于 WebBrowser", "關於 WebBrowser", "About WebBrowser")
    };
    for (int i = 0; i < 6; ++i) {
        GtkWidget* r = gtk_list_box_row_new();
        GtkWidget* lbl = gtk_label_new(cats[i]);
        gtk_label_set_xalign(GTK_LABEL(lbl), 0.0f);
        gtk_container_add(GTK_CONTAINER(r), lbl);
        gtk_list_box_insert(GTK_LIST_BOX(preferences_sidebar), r, -1);
    }
    gtk_box_pack_start(GTK_BOX(preferences_page), preferences_sidebar, FALSE, FALSE, 0);

    // 右侧可滚动设置内容区
    record_multi_mode = false;
    record_selection_columns.clear();

    GtkWidget* right_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand(right_container, TRUE);

    pref_data_toolbar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(pref_data_toolbar), 10);
    record_multi_button = gtk_button_new_with_label(tr_full("多选", "多選", "Select"));
    record_select_all_button = gtk_button_new_with_label(tr_full("全选", "全選", "Select all"));
    record_invert_button = gtk_button_new_with_label(tr_full("反选", "反選", "Invert"));
    record_delete_button = gtk_button_new_with_label(tr_full("删除选中", "刪除選中", "Delete selected"));
    record_copy_button = gtk_button_new_with_label(tr_full("复制选中", "複製選中", "Copy selected"));
    gtk_widget_set_can_focus(record_multi_button, FALSE);
    gtk_widget_set_can_focus(record_select_all_button, FALSE);
    gtk_widget_set_can_focus(record_invert_button, FALSE);
    gtk_widget_set_can_focus(record_delete_button, FALSE);
    gtk_widget_set_can_focus(record_copy_button, FALSE);
    pref_back_to_privacy_btn = gtk_button_new_with_label(tr_full("← 返回隐私与安全", "← 返回隱私與安全", "← Back to Privacy"));
    gtk_widget_set_can_focus(pref_back_to_privacy_btn, FALSE);
    g_signal_connect(pref_back_to_privacy_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        open_preferences_tab("privacy");
    }), NULL);
    gtk_box_pack_start(GTK_BOX(pref_data_toolbar), pref_back_to_privacy_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pref_data_toolbar), record_multi_button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pref_data_toolbar), record_select_all_button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pref_data_toolbar), record_invert_button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pref_data_toolbar), record_delete_button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pref_data_toolbar), record_copy_button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(right_container), pref_data_toolbar, FALSE, FALSE, 0);

    pref_right_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(pref_right_scroll), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_hexpand(pref_right_scroll, TRUE);
    gtk_widget_set_vexpand(pref_right_scroll, TRUE);
    preferences_stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(preferences_stack), GTK_STACK_TRANSITION_TYPE_NONE);
    gtk_stack_set_transition_duration(GTK_STACK(preferences_stack), 0);
    gtk_stack_set_vhomogeneous(GTK_STACK(preferences_stack), FALSE);
    gtk_stack_set_hhomogeneous(GTK_STACK(preferences_stack), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(preferences_stack), 20);
    gtk_container_add(GTK_CONTAINER(pref_right_scroll), preferences_stack);
    gtk_box_pack_start(GTK_BOX(right_container), pref_right_scroll, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(preferences_page), right_container, TRUE, TRUE, 0);

    g_signal_connect(record_multi_button, "clicked", G_CALLBACK(on_record_multi), NULL);
    g_signal_connect(record_select_all_button, "clicked", G_CALLBACK(on_record_select_all), NULL);
    g_signal_connect(record_invert_button, "clicked", G_CALLBACK(on_record_invert), NULL);
    g_signal_connect(record_delete_button, "clicked", G_CALLBACK(on_record_delete_selected), NULL);
    g_signal_connect(record_copy_button, "clicked", G_CALLBACK(on_record_copy_selected), NULL);

    // --- 分类 0: 常规 ---
    GtkWidget* gen_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget* gen_title = gtk_label_new(tr_full("常规", "一般", "General"));
    gtk_style_context_add_class(gtk_widget_get_style_context(gen_title), "fx-page-title");
    gtk_label_set_xalign(GTK_LABEL(gen_title), 0.0f);
    gtk_box_pack_start(GTK_BOX(gen_box), gen_title, FALSE, FALSE, 0);

    GtkWidget* gen_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_style_context_add_class(gtk_widget_get_style_context(gen_card), "fx-card");
    GtkWidget* gen_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(gen_grid), 12);
    gtk_grid_set_column_spacing(GTK_GRID(gen_grid), 18);

    GtkWidget* theme_label = gtk_label_new(tr_full("网站外观", "網站外觀", "Website appearance"));
    gtk_widget_set_halign(theme_label, GTK_ALIGN_START);
    pref_theme_combo = gtk_combo_box_text_new();
    g_signal_connect(pref_theme_combo, "scroll-event", G_CALLBACK(on_combo_ignore_scroll), NULL);
    gtk_widget_set_halign(pref_theme_combo, GTK_ALIGN_START);
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_theme_combo), "light", tr_full("浅色", "淺色", "Light"));
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_theme_combo), "dark", tr_full("深色", "深色", "Dark"));
    gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_theme_combo), ui_theme.c_str());
    g_signal_connect(pref_theme_combo, "changed", G_CALLBACK(+[](GtkComboBox*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_grid_attach(GTK_GRID(gen_grid), theme_label, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(gen_grid), pref_theme_combo, 1, 0, 1, 1);

    GtkWidget* lang_label = gtk_label_new(tr_full("语言", "語言", "Language"));
    gtk_widget_set_halign(lang_label, GTK_ALIGN_START);
    pref_lang_combo = gtk_combo_box_text_new();
    g_signal_connect(pref_lang_combo, "scroll-event", G_CALLBACK(on_combo_ignore_scroll), NULL);
    gtk_widget_set_halign(pref_lang_combo, GTK_ALIGN_START);
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_lang_combo), "zh", "简体中文");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_lang_combo), "zh-TW", "繁體中文");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_lang_combo), "en", "English");
    gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_lang_combo), ui_language.c_str());
    g_signal_connect(pref_lang_combo, "changed", G_CALLBACK(+[](GtkComboBox*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_grid_attach(GTK_GRID(gen_grid), lang_label, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(gen_grid), pref_lang_combo, 1, 1, 1, 1);

    GtkWidget* zoom_label = gtk_label_new(tr_full("默认缩放", "預設縮放", "Default Zoom"));
    gtk_widget_set_halign(zoom_label, GTK_ALIGN_START);
    pref_zoom_scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0.0, 100.0, 1.0);
    gtk_widget_set_size_request(pref_zoom_scale, 240, -1);
    gtk_widget_set_halign(pref_zoom_scale, GTK_ALIGN_START);
    gtk_range_set_value(GTK_RANGE(pref_zoom_scale), page_zoom_percent);
    gtk_scale_set_digits(GTK_SCALE(pref_zoom_scale), 0);
    gtk_scale_set_value_pos(GTK_SCALE(pref_zoom_scale), GTK_POS_RIGHT);
    gtk_scale_add_mark(GTK_SCALE(pref_zoom_scale), 0.0, GTK_POS_BOTTOM, "0%");
    gtk_scale_add_mark(GTK_SCALE(pref_zoom_scale), 50.0, GTK_POS_BOTTOM, "50%");
    gtk_scale_add_mark(GTK_SCALE(pref_zoom_scale), 100.0, GTK_POS_BOTTOM, "100%");
    g_signal_connect(pref_zoom_scale, "value-changed", G_CALLBACK(+[](GtkRange*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_grid_attach(GTK_GRID(gen_grid), zoom_label, 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(gen_grid), pref_zoom_scale, 1, 2, 1, 1);

    GtkWidget* dl_dir_label = gtk_label_new(tr_full("下载目录", "下載目錄", "Download Folder"));
    gtk_widget_set_halign(dl_dir_label, GTK_ALIGN_START);
    GtkWidget* dl_dir_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    pref_download_dir_entry = gtk_entry_new();
    gtk_widget_set_hexpand(pref_download_dir_entry, TRUE);
    gtk_entry_set_text(GTK_ENTRY(pref_download_dir_entry), download_dir.c_str());
    g_signal_connect(pref_download_dir_entry, "changed", G_CALLBACK(+[](GtkEditable*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    GtkWidget* dl_browse_btn = gtk_button_new_with_label(tr_full("浏览...", "瀏覽...", "Browse..."));
    gtk_widget_set_can_focus(dl_browse_btn, FALSE);
    g_signal_connect(dl_browse_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        GtkWidget* dlg = gtk_file_chooser_dialog_new(
            tr_full("选择下载目录", "選擇下載目錄", "Choose Download Folder"),
            main_window ? GTK_WINDOW(main_window) : NULL,
            GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER,
            tr_full("取消", "取消", "Cancel"), GTK_RESPONSE_CANCEL,
            tr_full("选择", "選擇", "Select"), GTK_RESPONSE_ACCEPT, NULL);
        gtk_file_chooser_set_current_folder(GTK_FILE_CHOOSER(dlg), download_dir.c_str());
        if (gtk_dialog_run(GTK_DIALOG(dlg)) == GTK_RESPONSE_ACCEPT) {
            gchar* folder = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dlg));
            if (folder) {
                if (pref_download_dir_entry) gtk_entry_set_text(GTK_ENTRY(pref_download_dir_entry), folder);
                g_free(folder);
            }
        }
        gtk_widget_destroy(dlg);
    }), NULL);
    gtk_box_pack_start(GTK_BOX(dl_dir_row), pref_download_dir_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(dl_dir_row), dl_browse_btn, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(gen_grid), dl_dir_label, 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(gen_grid), dl_dir_row, 1, 3, 1, 1);

    gtk_box_pack_start(GTK_BOX(gen_card), gen_grid, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(gen_box), gen_card, FALSE, FALSE, 0);

    // 备份与迁移卡片: 导出/导入用户数据
    GtkWidget* backup_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(backup_card), "fx-card");
    GtkWidget* backup_hdr = gtk_label_new(tr_full("用户数据备份与恢复", "使用者資料備份與還原", "User Data Backup & Restore"));
    gtk_style_context_add_class(gtk_widget_get_style_context(backup_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(backup_hdr), 0.0f);
    GtkWidget* backup_desc = gtk_label_new(tr_full("导出内容：历史记录、书签、网站权限、设置、主页壁纸、自定义搜索引擎及广告拦截规则。", "匯出內容：歷史記錄、書籤、網站權限、設定、主頁桌布、自訂搜尋引擎及廣告攔截規則。", "Exports history, bookmarks, site permissions, settings, home wallpaper, custom search engines, and adblock rules."));
    gtk_label_set_xalign(GTK_LABEL(backup_desc), 0.0f);
    gtk_label_set_line_wrap(GTK_LABEL(backup_desc), TRUE);
    GtkWidget* backup_btns = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget* export_btn = gtk_button_new_with_label(tr_full("导出用户数据", "匯出使用者資料", "Export User Data"));
    GtkWidget* import_btn = gtk_button_new_with_label(tr_full("导入用户数据...", "匯入使用者資料...", "Import User Data..."));
    gtk_widget_set_can_focus(export_btn, FALSE);
    gtk_widget_set_can_focus(import_btn, FALSE);

    g_signal_connect(export_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        ensure_dir_recursive(download_dir);
        save_settings();
        save_custom_search_engines();
        save_permissions();
        write_records(history_file, history_list);
        write_records(bookmark_file, bookmark_list);
        save_adblock_rules(adblock_rules_text);
        time_t now = time(0);
        struct tm* tm_info = localtime(&now);
        char ts[32] = "backup";
        if (tm_info) strftime(ts, sizeof(ts), "%Y%m%d_%H%M%S", tm_info);
        std::string out_name = std::string("WebBrowser_data_") + ts + ".tar.gz";
        std::string out_path = download_dir + (download_dir.back() == '/' ? "" : "/") + out_name;

        std::vector<std::string> targets;
        auto add_if_exists = [&](const std::string& rel) {
            std::string full = base_dir + "/" + rel;
            if (g_file_test(full.c_str(), G_FILE_TEST_EXISTS)) targets.push_back(rel);
        };
        add_if_exists("settings.conf");
        add_if_exists("search_engines.txt");
        add_if_exists("history/history.txt");
        add_if_exists("bookmarks/bookmarks.txt");
        add_if_exists("adblock/rules.txt");
        add_if_exists("permissions/permissions.txt");
        if (!home_wallpaper_file.empty()) {
            add_if_exists("home/" + home_wallpaper_file);
        }

        if (targets.empty()) {
            update_status_text(tr_full("没有可导出的用户数据", "沒有可匯出的使用者資料", "No user data to export"), TRUE);
            return;
        }
        std::vector<const gchar*> argv;
        argv.push_back("tar");
        argv.push_back("-czf");
        argv.push_back(out_path.c_str());
        argv.push_back("-C");
        argv.push_back(base_dir.c_str());
        for (const auto& t : targets) argv.push_back(t.c_str());
        argv.push_back(NULL);

        gint exit_status = 1;
        GError* err = nullptr;
        gboolean ok = g_spawn_sync(NULL, (gchar**)argv.data(), NULL, G_SPAWN_SEARCH_PATH, NULL, NULL, NULL, NULL, &exit_status, &err);
        if (err) g_error_free(err);
        if (ok && exit_status == 0) {
            update_status_text((std::string(tr_full("已导出: ", "已匯出: ", "Exported: ")) + out_name).c_str(), TRUE);
        } else {
            update_status_text(tr_full("导出失败", "匯出失敗", "Export failed"), TRUE);
        }
    }), NULL);

    g_signal_connect(import_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        GtkWidget* dlg = gtk_file_chooser_dialog_new(
            tr_full("选择要导入的数据压缩包", "選擇要匯入的資料壓縮檔", "Select User Data Backup"),
            main_window ? GTK_WINDOW(main_window) : NULL,
            GTK_FILE_CHOOSER_ACTION_OPEN,
            tr_full("取消", "取消", "Cancel"), GTK_RESPONSE_CANCEL,
            tr_full("导入", "匯入", "Import"), GTK_RESPONSE_ACCEPT, NULL);
        gtk_file_chooser_set_current_folder(GTK_FILE_CHOOSER(dlg), download_dir.c_str());
        GtkFileFilter* filter = gtk_file_filter_new();
        gtk_file_filter_set_name(filter, "WebBrowser Backup (*.tar.gz, *.tgz)");
        gtk_file_filter_add_pattern(filter, "*.tar.gz");
        gtk_file_filter_add_pattern(filter, "*.tgz");
        gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(dlg), filter);

        if (gtk_dialog_run(GTK_DIALOG(dlg)) == GTK_RESPONSE_ACCEPT) {
            gchar* filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dlg));
            if (filename) {
                std::vector<const gchar*> test_argv;
                test_argv.push_back("tar");
                test_argv.push_back("-tzf");
                test_argv.push_back(filename);
                test_argv.push_back(NULL);
                gint test_status = 1;
                GError* test_err = nullptr;
                gboolean test_ok = g_spawn_sync(NULL, (gchar**)test_argv.data(), NULL, G_SPAWN_SEARCH_PATH, NULL, NULL, NULL, NULL, &test_status, &test_err);
                if (test_err) g_error_free(test_err);

                gint exit_status = 1;
                gboolean ok = FALSE;
                if (test_ok && test_status == 0) {
                    g_unlink(settings_file.c_str());
                    g_unlink(search_engines_file.c_str());
                    g_unlink(history_file.c_str());
                    g_unlink(bookmark_file.c_str());
                    g_unlink(adblock_file.c_str());
                    g_unlink(permissions_file.c_str());
                    clear_dir_contents(base_dir + "/home");

                    std::vector<const gchar*> argv;
                    argv.push_back("tar");
                    argv.push_back("-xzf");
                    argv.push_back(filename);
                    argv.push_back("-C");
                    argv.push_back(base_dir.c_str());
                    argv.push_back(NULL);
                    GError* err = nullptr;
                    ok = g_spawn_sync(NULL, (gchar**)argv.data(), NULL, G_SPAWN_SEARCH_PATH, NULL, NULL, NULL, NULL, &exit_status, &err);
                    if (err) g_error_free(err);
                }
                g_free(filename);

                if (ok && exit_status == 0) {
                    ensure_dir_recursive(base_dir + "/permissions");
                    search_engine.clear();
                    load_custom_search_engines();
                    load_settings();
                    if (!has_search_engine()) {
                        search_engine.clear();
                        save_settings();
                    }
                    read_records(history_file, history_list);
                    read_records(bookmark_file, bookmark_list);
                    load_adblock_rules();
                    load_permissions();

                    apply_app_theme();
                    apply_ui_language();
                    refresh_all_home_tabs();
                    apply_privacy_and_security_policies();
                    apply_adblock_rules();
                    apply_sniffer_user_scripts();
                    apply_web_settings_to_all_tabs(false);
                    apply_zoom_to_all_tabs();
                    if (btn_sniffer_menu) gtk_widget_set_visible(btn_sniffer_menu, resource_sniffer_enabled);
                    refresh_history_ui();
                    refresh_bookmark_ui();
                    refresh_permission_ui();
                    rebuild_search_engines_ui();
                    reset_all_pref_drafts(true);
                    update_search_engine_in_all_tabs();
                    if (!has_search_engine()) {
                        update_status_text(tr_full("用户数据已导入", "使用者資料已匯入", "User data imported"), TRUE);
                    } else {
                        update_status_text(tr_full("用户数据已导入并生效", "使用者資料已匯入並生效", "User data imported and applied"), TRUE);
                    }
                } else {
                    update_status_text(tr_full("导入失败，请检查压缩包格式", "匯入失敗，請檢查壓縮檔格式", "Import failed: invalid archive"), TRUE);
                }
            }
        }
        gtk_widget_destroy(dlg);
    }), NULL);

    gtk_box_pack_start(GTK_BOX(backup_btns), export_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(backup_btns), import_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(backup_card), backup_hdr, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(backup_card), backup_desc, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(backup_card), backup_btns, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(gen_box), backup_card, FALSE, FALSE, 0);

    pref_gen_action_bar = create_pref_action_bar(G_CALLBACK(+[](GtkWidget*, gpointer) {
        bool theme_changed = false;
        bool lang_changed = false;
        bool zoom_changed = false;
        if (pref_theme_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_theme_combo));
            if (id && ui_theme != id) { ui_theme = id; theme_changed = true; }
        }
        if (pref_lang_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_lang_combo));
            if (id && ui_language != id) { ui_language = id; lang_changed = true; }
        }
        if (pref_zoom_scale) {
            double val = gtk_range_get_value(GTK_RANGE(pref_zoom_scale));
            if (std::lround(val) != std::lround(page_zoom_percent)) {
                page_zoom_percent = val;
                zoom_changed = true;
            }
        }
        if (pref_download_dir_entry) {
            std::string ndir = trim_whitespace(gtk_entry_get_text(GTK_ENTRY(pref_download_dir_entry)));
            if (!ndir.empty()) {
                download_dir = ndir;
                ensure_dir_recursive(download_dir);
            }
        }
        save_settings();
        if (theme_changed) { apply_app_theme(); refresh_all_home_tabs(); }
        if (lang_changed) {
            apply_ui_language();
            apply_web_settings_to_all_tabs(true);
        }
        if (zoom_changed) apply_zoom_to_all_tabs();
        update_pref_action_bars_visibility();
        update_status_text(tr_full("常规设置已应用", "一般設定已套用", "General settings applied"), TRUE);
    }));
    gtk_box_pack_start(GTK_BOX(gen_box), pref_gen_action_bar, FALSE, FALSE, 0);
    gtk_stack_add_named(GTK_STACK(preferences_stack), gen_box, "general");

    // --- 分类 1: 主页 ---
    GtkWidget* home_set_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget* home_set_title = gtk_label_new(tr_full("主页", "主頁", "Home"));
    gtk_style_context_add_class(gtk_widget_get_style_context(home_set_title), "fx-page-title");
    gtk_label_set_xalign(GTK_LABEL(home_set_title), 0.0f);
    gtk_box_pack_start(GTK_BOX(home_set_box), home_set_title, FALSE, FALSE, 0);

    GtkWidget* home_bg_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_style_context_add_class(gtk_widget_get_style_context(home_bg_card), "fx-card");
    GtkWidget* home_bg_hdr = gtk_label_new(tr_full("主页背景与外观", "主頁背景與外觀", "Home Background & Appearance"));
    gtk_style_context_add_class(gtk_widget_get_style_context(home_bg_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(home_bg_hdr), 0.0f);
    gtk_box_pack_start(GTK_BOX(home_bg_card), home_bg_hdr, FALSE, FALSE, 0);

    GtkWidget* home_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(home_grid), 12);
    gtk_grid_set_column_spacing(GTK_GRID(home_grid), 18);

    GtkWidget* bg_lbl = gtk_label_new(tr_full("背景样式", "背景樣式", "Background Style"));
    gtk_widget_set_halign(bg_lbl, GTK_ALIGN_START);
    pref_home_bg_combo = gtk_combo_box_text_new();
    g_signal_connect(pref_home_bg_combo, "scroll-event", G_CALLBACK(on_combo_ignore_scroll), NULL);
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_home_bg_combo), "default", tr_full("自动", "自動", "Auto"));
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_home_bg_combo), "light", tr_full("浅色", "淺色", "Light"));
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_home_bg_combo), "dark", tr_full("深色", "深色", "Dark"));
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_home_bg_combo), "custom", tr_full("图片", "圖片", "Image"));
    if (!gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_home_bg_combo), home_bg_mode.c_str())) {
        gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_home_bg_combo), "default");
    }
    g_signal_connect(pref_home_bg_combo, "changed", G_CALLBACK(+[](GtkComboBox*, gpointer) {
        sync_home_wp_controls();
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_grid_attach(GTK_GRID(home_grid), bg_lbl, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(home_grid), pref_home_bg_combo, 1, 0, 1, 1);

    pref_home_wp_title_lbl = gtk_label_new(tr_full("背景图片", "背景圖片", "Wallpaper"));
    gtk_widget_set_halign(pref_home_wp_title_lbl, GTK_ALIGN_START);
    pref_home_wp_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    pref_home_wp_label = gtk_label_new("");
    gtk_label_set_ellipsize(GTK_LABEL(pref_home_wp_label), PANGO_ELLIPSIZE_END);
    gtk_label_set_max_width_chars(GTK_LABEL(pref_home_wp_label), 24);
    pref_home_wp_btn = gtk_button_new_with_label(tr_full("选择图片...", "選擇圖片...", "Select Image..."));
    gtk_widget_set_can_focus(pref_home_wp_btn, FALSE);
    pref_home_wp_del_btn = gtk_button_new_with_label(tr_full("删除", "刪除", "Delete"));
    gtk_widget_set_can_focus(pref_home_wp_del_btn, FALSE);
    pref_pending_wallpaper_file = home_wallpaper_file;

    g_signal_connect(pref_home_wp_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        GtkWidget* dlg = gtk_file_chooser_dialog_new(
            tr_full("选择主页背景图片", "選擇主頁背景圖片", "Choose Home Wallpaper"),
            main_window ? GTK_WINDOW(main_window) : NULL,
            GTK_FILE_CHOOSER_ACTION_OPEN,
            tr_full("取消", "取消", "Cancel"), GTK_RESPONSE_CANCEL,
            tr_full("选择", "選擇", "Select"), GTK_RESPONSE_ACCEPT, NULL);
        GtkFileFilter* filter = gtk_file_filter_new();
        gtk_file_filter_set_name(filter, "Images (*.png, *.jpg, *.jpeg)");
        gtk_file_filter_add_pattern(filter, "*.png");
        gtk_file_filter_add_pattern(filter, "*.jpg");
        gtk_file_filter_add_pattern(filter, "*.jpeg");
        gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(dlg), filter);

        if (gtk_dialog_run(GTK_DIALOG(dlg)) == GTK_RESPONSE_ACCEPT) {
            gchar* src = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dlg));
            if (src) {
                std::string src_str(src);
                g_free(src);
                size_t dot = src_str.rfind('.');
                std::string ext = (dot != std::string::npos) ? to_lower_ascii(src_str.substr(dot)) : ".png";
                std::string dest_name = "wallpaper" + ext;
                std::string dest_dir = base_dir + "/home";
                ensure_dir_recursive(dest_dir);
                std::string dest_path = dest_dir + "/" + dest_name;
                gchar* contents = nullptr;
                gsize len = 0;
                if (g_file_get_contents(src_str.c_str(), &contents, &len, NULL)) {
                    if (g_file_set_contents(dest_path.c_str(), contents, len, NULL)) {
                        pref_pending_wallpaper_file = dest_name;
                        if (pref_home_bg_combo) gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_home_bg_combo), "custom");
                        sync_home_wp_controls(true);
                        update_pref_action_bars_visibility();
                    }
                    g_free(contents);
                }
            }
        }
        gtk_widget_destroy(dlg);
    }), NULL);

    g_signal_connect(pref_home_wp_del_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        pref_pending_wallpaper_file.clear();
        sync_home_wp_controls();
        update_pref_action_bars_visibility();
    }), NULL);

    gtk_widget_set_no_show_all(pref_home_wp_btn, TRUE);
    gtk_widget_set_no_show_all(pref_home_wp_label, TRUE);
    gtk_widget_set_no_show_all(pref_home_wp_del_btn, TRUE);
    gtk_box_pack_start(GTK_BOX(pref_home_wp_row), pref_home_wp_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pref_home_wp_row), pref_home_wp_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pref_home_wp_row), pref_home_wp_del_btn, FALSE, FALSE, 0);
    gtk_widget_set_no_show_all(pref_home_wp_title_lbl, TRUE);
    gtk_widget_set_no_show_all(pref_home_wp_row, TRUE);
    gtk_grid_attach(GTK_GRID(home_grid), pref_home_wp_title_lbl, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(home_grid), pref_home_wp_row, 1, 1, 1, 1);

    GtkWidget* op_lbl = gtk_label_new(tr_full("搜索框不透明度", "搜尋框不透明度", "Search Box Opacity"));
    gtk_widget_set_halign(op_lbl, GTK_ALIGN_START);
    pref_home_opacity_scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 10.0, 100.0, 5.0);
    gtk_widget_set_size_request(pref_home_opacity_scale, 240, -1);
    gtk_widget_set_halign(pref_home_opacity_scale, GTK_ALIGN_START);
    gtk_range_set_value(GTK_RANGE(pref_home_opacity_scale), home_search_opacity);
    gtk_scale_set_digits(GTK_SCALE(pref_home_opacity_scale), 0);
    gtk_scale_set_value_pos(GTK_SCALE(pref_home_opacity_scale), GTK_POS_RIGHT);
    gtk_scale_add_mark(GTK_SCALE(pref_home_opacity_scale), 10.0, GTK_POS_BOTTOM, "10%");
    gtk_scale_add_mark(GTK_SCALE(pref_home_opacity_scale), 50.0, GTK_POS_BOTTOM, "50%");
    gtk_scale_add_mark(GTK_SCALE(pref_home_opacity_scale), 100.0, GTK_POS_BOTTOM, "100%");
    g_signal_connect(pref_home_opacity_scale, "value-changed", G_CALLBACK(+[](GtkRange*, gpointer) {
        if (pref_home_preview_da) gtk_widget_queue_draw(pref_home_preview_da);
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_grid_attach(GTK_GRID(home_grid), op_lbl, 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(home_grid), pref_home_opacity_scale, 1, 2, 1, 1);

    gtk_box_pack_start(GTK_BOX(home_bg_card), home_grid, FALSE, FALSE, 0);

    pref_home_bookmarks_check = gtk_check_button_new_with_label(tr_full("允许在主页搜索框下方显示书签", "允許在主頁搜尋框下方顯示書籤", "Show bookmarks below home search box"));
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_home_bookmarks_check), home_show_bookmarks);
    g_signal_connect(pref_home_bookmarks_check, "toggled", G_CALLBACK(+[](GtkToggleButton*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_box_pack_start(GTK_BOX(home_bg_card), pref_home_bookmarks_check, FALSE, FALSE, 0);

    GtkWidget* preview_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    GtkWidget* preview_lbl = gtk_label_new(tr_full("效果预览", "效果預覽", "Preview"));
    gtk_widget_set_halign(preview_lbl, GTK_ALIGN_START);
    gtk_widget_set_valign(preview_lbl, GTK_ALIGN_CENTER);
    pref_home_preview_da = gtk_drawing_area_new();
    gtk_widget_set_size_request(pref_home_preview_da, 260, 146);
    g_signal_connect(pref_home_preview_da, "draw", G_CALLBACK(on_home_preview_draw), NULL);
    gtk_box_pack_start(GTK_BOX(preview_row), preview_lbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(preview_row), pref_home_preview_da, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(home_bg_card), preview_row, FALSE, FALSE, 0);
    sync_home_wp_controls();

    gtk_box_pack_start(GTK_BOX(home_set_box), home_bg_card, FALSE, FALSE, 0);

    pref_home_action_bar = create_pref_action_bar(G_CALLBACK(+[](GtkWidget*, gpointer) {
        std::string chosen_bg = "default";
        if (pref_home_bg_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_home_bg_combo));
            if (id) chosen_bg = id;
        }
        if (chosen_bg == "custom") {
            std::string wp_path = pref_pending_wallpaper_file.empty() ? "" : (base_dir + "/home/" + pref_pending_wallpaper_file);
            if (pref_pending_wallpaper_file.empty() || !g_file_test(wp_path.c_str(), G_FILE_TEST_EXISTS)) {
                chosen_bg = "default";
                pref_pending_wallpaper_file.clear();
                pref_syncing_ui = true;
                if (pref_home_bg_combo) gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_home_bg_combo), "default");
                pref_syncing_ui = false;
            }
        }
        home_bg_mode = chosen_bg;
        home_wallpaper_file = pref_pending_wallpaper_file;
        if (pref_home_opacity_scale) {
            home_search_opacity = gtk_range_get_value(GTK_RANGE(pref_home_opacity_scale));
        }
        if (pref_home_bookmarks_check) {
            home_show_bookmarks = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_home_bookmarks_check));
        }
        save_settings();
        sync_home_wp_controls();
        refresh_all_home_tabs();
        update_pref_action_bars_visibility();
        update_status_text(tr_full("主页设置已应用", "主頁設定已套用", "Home settings applied"), TRUE);
    }));
    gtk_box_pack_start(GTK_BOX(home_set_box), pref_home_action_bar, FALSE, FALSE, 0);
    gtk_stack_add_named(GTK_STACK(preferences_stack), home_set_box, "home");

    // --- 分类 2: 搜索 ---
    GtkWidget* srch_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget* srch_title = gtk_label_new(tr_full("搜索", "搜尋", "Search"));
    gtk_style_context_add_class(gtk_widget_get_style_context(srch_title), "fx-page-title");
    gtk_label_set_xalign(GTK_LABEL(srch_title), 0.0f);
    gtk_box_pack_start(GTK_BOX(srch_box), srch_title, FALSE, FALSE, 0);

    GtkWidget* srch_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(srch_card), "fx-card");
    GtkWidget* srch_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    GtkWidget* search_label = gtk_label_new(tr_full("默认搜索引擎", "預設搜尋引擎", "Default Search Engine"));
    gtk_widget_set_halign(search_label, GTK_ALIGN_START);
    pref_search_combo = gtk_combo_box_text_new();
    g_signal_connect(pref_search_combo, "scroll-event", G_CALLBACK(on_combo_ignore_scroll), NULL);
    g_signal_connect(pref_search_combo, "changed", G_CALLBACK(+[](GtkComboBox*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);

    gtk_box_pack_start(GTK_BOX(srch_row), search_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(srch_row), pref_search_combo, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(srch_card), srch_row, FALSE, FALSE, 0);

    GtkWidget* srch_desc = gtk_label_new(tr_full("地址栏搜索、新标签页与划词搜索将使用所选搜索引擎。", "網址列搜尋、新分頁與劃詞搜尋將使用所選搜尋引擎。", "Used for address bar searches, new tabs, and text selection search."));
    gtk_label_set_xalign(GTK_LABEL(srch_desc), 0.0f);
    gtk_label_set_line_wrap(GTK_LABEL(srch_desc), TRUE);
    gtk_box_pack_start(GTK_BOX(srch_card), srch_desc, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(srch_box), srch_card, FALSE, FALSE, 0);

    // 卡片 2: 管理与添加搜索引擎
    GtkWidget* srch_mgr_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(srch_mgr_card), "fx-card");
    GtkWidget* srch_mgr_hdr = gtk_label_new(tr_full("管理搜索引擎", "管理搜尋引擎", "Manage Search Engines"));
    gtk_style_context_add_class(gtk_widget_get_style_context(srch_mgr_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(srch_mgr_hdr), 0.0f);
    gtk_box_pack_start(GTK_BOX(srch_mgr_card), srch_mgr_hdr, FALSE, FALSE, 0);

    pref_search_list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_box_pack_start(GTK_BOX(srch_mgr_card), pref_search_list_box, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(srch_mgr_card), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL), FALSE, FALSE, 4);

    GtkWidget* srch_add_hdr = gtk_label_new(tr_full("添加自定义搜索引擎", "新增自訂搜尋引擎", "Add Custom Search Engine"));
    gtk_style_context_add_class(gtk_widget_get_style_context(srch_add_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(srch_add_hdr), 0.0f);
    gtk_box_pack_start(GTK_BOX(srch_mgr_card), srch_add_hdr, FALSE, FALSE, 0);

    GtkWidget* add_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(add_grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(add_grid), 14);

    GtkWidget* cname_lbl = gtk_label_new(tr_full("搜索引擎名称", "搜尋引擎名稱", "Engine Name"));
    gtk_widget_set_halign(cname_lbl, GTK_ALIGN_START);
    pref_custom_search_name_entry = gtk_entry_new();
    gtk_widget_set_hexpand(pref_custom_search_name_entry, TRUE);
    gtk_entry_set_placeholder_text(GTK_ENTRY(pref_custom_search_name_entry), "*");

    GtkWidget* curl_lbl = gtk_label_new(tr_full("引擎 URL", "引擎 URL", "Engine URL"));
    gtk_widget_set_halign(curl_lbl, GTK_ALIGN_START);
    pref_custom_search_url_entry = gtk_entry_new();
    gtk_widget_set_hexpand(pref_custom_search_url_entry, TRUE);
    gtk_entry_set_placeholder_text(GTK_ENTRY(pref_custom_search_url_entry), "https://www.*.com/search?q=");

    g_signal_connect(pref_custom_search_name_entry, "populate-popup", G_CALLBACK(on_url_entry_populate_popup), NULL);
    g_signal_connect(pref_custom_search_url_entry, "populate-popup", G_CALLBACK(on_url_entry_populate_popup), NULL);

    gtk_grid_attach(GTK_GRID(add_grid), cname_lbl, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(add_grid), pref_custom_search_name_entry, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(add_grid), curl_lbl, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(add_grid), pref_custom_search_url_entry, 1, 1, 1, 1);
    gtk_box_pack_start(GTK_BOX(srch_mgr_card), add_grid, FALSE, FALSE, 0);

    pref_add_se_btn = gtk_button_new_with_label(tr_full("添加", "新增", "Add"));
    gtk_widget_set_halign(pref_add_se_btn, GTK_ALIGN_END);
    gtk_widget_set_can_focus(pref_add_se_btn, FALSE);
    gtk_widget_set_sensitive(pref_add_se_btn, FALSE);

    auto validate_add_se_cb = G_CALLBACK(+[](GtkEditable*, gpointer) {
        if (!pref_add_se_btn) return;
        std::string n = pref_custom_search_name_entry ? trim_whitespace(gtk_entry_get_text(GTK_ENTRY(pref_custom_search_name_entry))) : "";
        std::string u = pref_custom_search_url_entry ? trim_whitespace(gtk_entry_get_text(GTK_ENTRY(pref_custom_search_url_entry))) : "";
        gtk_widget_set_sensitive(pref_add_se_btn, !n.empty() && !u.empty());
    });
    g_signal_connect(pref_custom_search_name_entry, "changed", validate_add_se_cb, NULL);
    g_signal_connect(pref_custom_search_url_entry, "changed", validate_add_se_cb, NULL);

    g_signal_connect(pref_add_se_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        std::string name = pref_custom_search_name_entry ? trim_whitespace(gtk_entry_get_text(GTK_ENTRY(pref_custom_search_name_entry))) : "";
        std::string url = pref_custom_search_url_entry ? trim_whitespace(gtk_entry_get_text(GTK_ENTRY(pref_custom_search_url_entry))) : "";
        if (name.empty() || url.empty()) {
            update_status_text(tr_full("请完整填写搜索引擎名称和引擎 URL", "請完整填寫搜尋引擎名稱與引擎 URL", "Please fill in engine name and search URL"), TRUE);
            return;
        }
        int max_num = 0;
        for (const auto& ce : custom_search_engines) {
            if (ce.id.rfind("custom_", 0) == 0) {
                int v = atoi(ce.id.c_str() + 7);
                if (v > max_num) max_num = v;
            }
        }
        CustomSearchEngine item;
        item.id = "custom_" + std::to_string(max_num + 1);
        item.name = name;
        item.search_url = url;
        custom_search_engines.push_back(item);
        save_custom_search_engines();
        if (search_engine.empty()) {
            search_engine = item.id;
            save_settings();
            update_search_engine_in_all_tabs();
        }
        if (pref_custom_search_name_entry) gtk_entry_set_text(GTK_ENTRY(pref_custom_search_name_entry), "");
        if (pref_custom_search_url_entry) gtk_entry_set_text(GTK_ENTRY(pref_custom_search_url_entry), "");
        if (pref_add_se_btn) gtk_widget_set_sensitive(pref_add_se_btn, FALSE);
        rebuild_search_engines_ui();
        update_status_text((std::string(tr_full("已添加搜索引擎: ", "已新增搜尋引擎: ", "Added search engine: ")) + name).c_str(), TRUE);
    }), NULL);
    gtk_box_pack_start(GTK_BOX(srch_mgr_card), pref_add_se_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(srch_box), srch_mgr_card, FALSE, FALSE, 0);
    pref_srch_action_bar = create_pref_action_bar(G_CALLBACK(+[](GtkWidget*, gpointer) {
        const gchar* id = pref_search_combo ? gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_search_combo)) : nullptr;
        if (id) {
            search_engine = id;
            save_settings();
            update_search_engine_in_all_tabs();
        }
        update_pref_action_bars_visibility();
        update_status_text(tr_full("搜索设置已应用", "搜尋設定已套用", "Search settings applied"), TRUE);
    }));
    gtk_box_pack_start(GTK_BOX(srch_box), pref_srch_action_bar, FALSE, FALSE, 0);
    rebuild_search_engines_ui();
    gtk_stack_add_named(GTK_STACK(preferences_stack), srch_box, "search");

    // --- 分类 2: 隐私与安全 ---
    GtkWidget* priv_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget* priv_title = gtk_label_new(tr_full("隐私与安全", "隱私與安全", "Privacy & Security"));
    gtk_style_context_add_class(gtk_widget_get_style_context(priv_title), "fx-page-title");
    gtk_label_set_xalign(GTK_LABEL(priv_title), 0.0f);
    gtk_box_pack_start(GTK_BOX(priv_box), priv_title, FALSE, FALSE, 0);

    // 卡片 A: 隐私与安全策略（仅放策略下拉框与安全开关）
    GtkWidget* priv_policy_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_style_context_add_class(gtk_widget_get_style_context(priv_policy_card), "fx-card");
    GtkWidget* priv_policy_hdr = gtk_label_new(tr_full("隐私与安全策略", "隱私與安全原則", "Privacy & Security Policies"));
    gtk_style_context_add_class(gtk_widget_get_style_context(priv_policy_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(priv_policy_hdr), 0.0f);
    gtk_box_pack_start(GTK_BOX(priv_policy_card), priv_policy_hdr, FALSE, FALSE, 0);

    GtkWidget* priv_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(priv_grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(priv_grid), 16);

    GtkWidget* cookie_lbl = gtk_label_new(tr_full("Cookies 策略", "Cookies 原則", "Cookies Policy"));
    gtk_widget_set_halign(cookie_lbl, GTK_ALIGN_START);
    pref_cookie_combo = gtk_combo_box_text_new();
    g_signal_connect(pref_cookie_combo, "scroll-event", G_CALLBACK(on_combo_ignore_scroll), NULL);
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_cookie_combo), "always", tr_full("允许所有 Cookies", "允許所有 Cookies", "Allow all Cookies"));
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_cookie_combo), "no_third_party", tr_full("阻止第三方追踪 Cookies", "封鎖第三方追蹤 Cookies", "Block third-party Cookies"));
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_cookie_combo), "never", tr_full("阻止所有 Cookies", "封鎖所有 Cookies", "Block all Cookies"));
    gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_cookie_combo), cookie_policy.c_str());
    g_signal_connect(pref_cookie_combo, "changed", G_CALLBACK(+[](GtkComboBox*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_grid_attach(GTK_GRID(priv_grid), cookie_lbl, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(priv_grid), pref_cookie_combo, 1, 0, 1, 1);

    GtkWidget* perm_policy_lbl = gtk_label_new(tr_full("网站权限策略", "網站權限原則", "Permissions Policy"));
    gtk_widget_set_halign(perm_policy_lbl, GTK_ALIGN_START);
    pref_perm_policy_combo = gtk_combo_box_text_new();
    g_signal_connect(pref_perm_policy_combo, "scroll-event", G_CALLBACK(on_combo_ignore_scroll), NULL);
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_perm_policy_combo), "ask", tr_full("每次询问", "每次詢問", "Ask every time"));
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(pref_perm_policy_combo), "deny", tr_full("默认拒绝所有未授权请求", "預設拒絕所有未授權請求", "Block all new permission requests"));
    gtk_combo_box_set_active_id(GTK_COMBO_BOX(pref_perm_policy_combo), permission_policy.c_str());
    g_signal_connect(pref_perm_policy_combo, "changed", G_CALLBACK(+[](GtkComboBox*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_grid_attach(GTK_GRID(priv_grid), perm_policy_lbl, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(priv_grid), pref_perm_policy_combo, 1, 1, 1, 1);
    gtk_box_pack_start(GTK_BOX(priv_policy_card), priv_grid, FALSE, FALSE, 0);

    pref_media_check = gtk_check_button_new_with_label(tr_full("阻止网站自动播放音视频", "封鎖網站自動播放影音", "Block autoplay of audio and video"));
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_media_check), media_requires_gesture);
    g_signal_connect(pref_media_check, "toggled", G_CALLBACK(+[](GtkToggleButton*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);

    pref_tls_check = gtk_check_button_new_with_label(tr_full("忽略无效或自签名 HTTPS 证书警告", "忽略無效或自簽名 HTTPS 憑證警告", "Ignore invalid or self-signed HTTPS certificate errors"));
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_tls_check), ignore_tls_errors);
    g_signal_connect(pref_tls_check, "toggled", G_CALLBACK(+[](GtkToggleButton*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);

    gtk_box_pack_start(GTK_BOX(priv_policy_card), pref_media_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(priv_policy_card), pref_tls_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(priv_box), priv_policy_card, FALSE, FALSE, 0);

    // 卡片 B: 数据与权限管理（整齐双列排版，仅包含 4 项管理入口）
    GtkWidget* priv_manage_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(priv_manage_card), "fx-card");
    GtkWidget* priv_manage_hdr = gtk_label_new(tr_full("数据与权限管理", "資料與權限管理", "Data & Permissions Management"));
    gtk_style_context_add_class(gtk_widget_get_style_context(priv_manage_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(priv_manage_hdr), 0.0f);
    gtk_box_pack_start(GTK_BOX(priv_manage_card), priv_manage_hdr, FALSE, FALSE, 0);

    GtkWidget* manage_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(manage_grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(manage_grid), 16);
    int mrow = 0;
    auto add_manage_row = [&](const char* title_txt, const char* desc_txt, const char* btn_txt, const char* target_page) {
        GtkWidget* info_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
        gtk_widget_set_hexpand(info_box, TRUE);
        GtkWidget* t_lbl = gtk_label_new(title_txt);
        gtk_label_set_xalign(GTK_LABEL(t_lbl), 0.0f);
        GtkWidget* d_lbl = gtk_label_new(desc_txt);
        gtk_label_set_xalign(GTK_LABEL(d_lbl), 0.0f);
        gtk_widget_set_opacity(d_lbl, 0.72);
        gtk_box_pack_start(GTK_BOX(info_box), t_lbl, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(info_box), d_lbl, FALSE, FALSE, 0);

        GtkWidget* btn = gtk_button_new_with_label(btn_txt);
        gtk_widget_set_can_focus(btn, FALSE);
        gtk_widget_set_valign(btn, GTK_ALIGN_CENTER);
        gtk_widget_set_size_request(btn, 140, -1);
        g_object_set_data(G_OBJECT(btn), "wb_target_page", (gpointer)target_page);
        g_signal_connect(btn, "clicked", G_CALLBACK(+[](GtkWidget* b, gpointer) {
            const char* page = static_cast<const char*>(g_object_get_data(G_OBJECT(b), "wb_target_page"));
            if (page) open_preferences_tab(page);
        }), NULL);

        gtk_grid_attach(GTK_GRID(manage_grid), info_box, 0, mrow, 1, 1);
        gtk_grid_attach(GTK_GRID(manage_grid), btn, 1, mrow, 1, 1);
        mrow++;
    };

    add_manage_row(
        tr_full("Cookies 与站点数据", "Cookies 與網站資料", "Cookies & Site Data"),
        tr_full("查看或删除网站保存的登录态与 Cookie", "檢視或刪除網站儲存的登入狀態與 Cookie", "View or remove cookies stored by websites"),
        tr_full("管理 Cookies...", "管理 Cookies...", "Manage Cookies..."),
        "cookies");
    add_manage_row(
        tr_full("网站权限", "網站權限", "Site Permissions"),
        tr_full("管理已记住的通知、剪贴板、指针锁定与 DRM 授权", "管理已記住的通知、剪貼簿、指標鎖定與 DRM 授權", "Manage saved notification, clipboard, pointer lock & DRM decisions"),
        tr_full("管理网站权限...", "管理網站權限...", "Manage Permissions..."),
        "permissions");
    add_manage_row(
        tr_full("浏览历史记录", "瀏覽歷史記錄", "Browsing History"),
        tr_full("浏览、复制或批量清理访问过的网页记录", "瀏覽、複製或批次清理造訪過的網頁記錄", "Browse, copy, or remove visited pages"),
        tr_full("管理历史记录...", "管理歷史記錄...", "Manage History..."),
        "history");
    add_manage_row(
        tr_full("书签", "書籤", "Bookmarks"),
        tr_full("管理已收藏的网页书签", "管理已收藏的網頁書籤", "Manage your saved bookmarks"),
        tr_full("管理书签...", "管理書籤...", "Manage Bookmarks..."),
        "bookmarks");

    gtk_box_pack_start(GTK_BOX(priv_manage_card), manage_grid, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(priv_box), priv_manage_card, FALSE, FALSE, 0);

    // 卡片 B2: 网页缓存（独立大类，放置删除网页缓存按钮）
    GtkWidget* cache_card = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_style_context_add_class(gtk_widget_get_style_context(cache_card), "fx-card");
    GtkWidget* cache_info_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_widget_set_hexpand(cache_info_box, TRUE);
    GtkWidget* cache_hdr = gtk_label_new(tr_full("网页缓存", "網頁快取", "Web Cache"));
    gtk_style_context_add_class(gtk_widget_get_style_context(cache_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(cache_hdr), 0.0f);
    GtkWidget* cache_desc = gtk_label_new(tr_full("立即清理已缓存的网页图片、脚本与临时资源", "立即清理已快取的網頁圖片、指令碼與暫存資源", "Clear cached web images, scripts, and temporary files"));
    gtk_label_set_xalign(GTK_LABEL(cache_desc), 0.0f);
    gtk_widget_set_opacity(cache_desc, 0.72);
    gtk_box_pack_start(GTK_BOX(cache_info_box), cache_hdr, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cache_info_box), cache_desc, FALSE, FALSE, 0);

    GtkWidget* clear_cache_btn = gtk_button_new_with_label(tr_full("删除网页缓存", "刪除網頁快取", "Clear Web Cache"));
    gtk_widget_set_can_focus(clear_cache_btn, FALSE);
    gtk_widget_set_valign(clear_cache_btn, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(clear_cache_btn, 140, -1);
    g_signal_connect(clear_cache_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        if (data_manager) {
            webkit_website_data_manager_clear(
                data_manager,
                (WebKitWebsiteDataTypes)(WEBKIT_WEBSITE_DATA_DISK_CACHE | WEBKIT_WEBSITE_DATA_MEMORY_CACHE),
                0, NULL, NULL, NULL);
            update_status_text(tr_full("已删除网页缓存", "已刪除網頁快取", "Web cache cleared"), TRUE);
        }
    }), NULL);
    gtk_box_pack_start(GTK_BOX(cache_card), cache_info_box, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(cache_card), clear_cache_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(priv_box), cache_card, FALSE, FALSE, 0);

    // 卡片 C: 自定义广告拦截（默认无规则，需用户自行写入）
    GtkWidget* ad_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(ad_card), "fx-card");
    GtkWidget* ad_hdr = gtk_label_new(tr_full("广告拦截", "廣告攔截", "Ad Blocker"));
    gtk_style_context_add_class(gtk_widget_get_style_context(ad_hdr), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(ad_hdr), 0.0f);
    gtk_box_pack_start(GTK_BOX(ad_card), ad_hdr, FALSE, FALSE, 0);

    pref_ad_check = gtk_check_button_new_with_label(tr_full("启用自定义广告拦截", "啟用自訂廣告攔截", "Enable custom ad blocker"));
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_ad_check), adblock_enabled);
    g_signal_connect(pref_ad_check, "toggled", G_CALLBACK(+[](GtkToggleButton*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_box_pack_start(GTK_BOX(ad_card), pref_ad_check, FALSE, FALSE, 0);

    GtkWidget* ad_hint = gtk_label_new(tr_full("每行填写一条拦截域名或关键词：", "每行填寫一條攔截網域或關鍵字：", "One domain or keyword per line:"));
    gtk_label_set_xalign(GTK_LABEL(ad_hint), 0.0f);
    gtk_label_set_line_wrap(GTK_LABEL(ad_hint), TRUE);
    gtk_box_pack_start(GTK_BOX(ad_card), ad_hint, FALSE, FALSE, 0);

    GtkWidget* ad_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_size_request(ad_scroll, -1, 130);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(ad_scroll), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    GtkWidget* ad_textview = gtk_text_view_new();
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(ad_textview), GTK_WRAP_WORD_CHAR);
    g_signal_connect(ad_textview, "button-press-event", G_CALLBACK(+[](GtkWidget*, GdkEventButton* ev, gpointer) -> gboolean {
        return ev && ev->button == 3;
    }), NULL);
    pref_ad_buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(ad_textview));
    gtk_text_buffer_set_text(pref_ad_buf, adblock_rules_text.c_str(), -1);
    g_signal_connect(pref_ad_buf, "changed", G_CALLBACK(+[](GtkTextBuffer*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    }), NULL);
    gtk_container_add(GTK_CONTAINER(ad_scroll), ad_textview);
    gtk_box_pack_start(GTK_BOX(ad_card), ad_scroll, FALSE, FALSE, 0);

    adblock_status_lbl = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(adblock_status_lbl), 0.0f);
    gtk_box_pack_start(GTK_BOX(ad_card), adblock_status_lbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(priv_box), ad_card, FALSE, FALSE, 0);
    if (adblock_status_lbl && GTK_IS_LABEL(adblock_status_lbl)) {
        gtk_label_set_text(GTK_LABEL(adblock_status_lbl),
            adblock_enabled
                ? tr_full("广告拦截已启用", "廣告攔截已啟用", "Ad blocker is active")
                : tr_full("广告拦截已关闭", "廣告攔截已關閉", "Ad blocker is disabled"));
    }

    pref_priv_action_bar = create_pref_action_bar(G_CALLBACK(+[](GtkWidget*, gpointer) {
        bool policy_changed = false;
        bool media_changed = false;
        bool ad_changed = false;
        if (pref_cookie_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_cookie_combo));
            if (id && cookie_policy != id) { cookie_policy = id; policy_changed = true; }
        }
        if (pref_perm_policy_combo) {
            const gchar* id = gtk_combo_box_get_active_id(GTK_COMBO_BOX(pref_perm_policy_combo));
            if (id && permission_policy != id) { permission_policy = id; }
        }
        if (pref_media_check) {
            bool val = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_media_check));
            if (val != media_requires_gesture) { media_requires_gesture = val; media_changed = true; }
        }
        if (pref_tls_check) {
            bool val = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_tls_check));
            if (val != ignore_tls_errors) { ignore_tls_errors = val; policy_changed = true; }
        }
        if (pref_ad_check) {
            bool val = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_ad_check));
            if (val != adblock_enabled) { adblock_enabled = val; ad_changed = true; }
        }
        if (pref_ad_buf) {
            std::string rules = get_pref_ad_buffer_text();
            if (rules != adblock_rules_text) {
                save_adblock_rules(rules);
                ad_changed = true;
            }
        }
        save_settings();
        if (policy_changed) apply_privacy_and_security_policies();
        if (media_changed) apply_web_settings_to_all_tabs(false);
        if (ad_changed) apply_adblock_rules();
        update_pref_action_bars_visibility();
        update_status_text(tr_full("隐私与安全设置已应用", "隱私與安全設定已套用", "Privacy & security settings applied"), TRUE);
    }));
    gtk_box_pack_start(GTK_BOX(priv_box), pref_priv_action_bar, FALSE, FALSE, 0);
    gtk_stack_add_named(GTK_STACK(preferences_stack), priv_box, "privacy");

    // --- 分类 3: 高级 ---
    GtkWidget* dev_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget* dev_title = gtk_label_new(tr_full("高级", "進階", "Advanced"));
    gtk_style_context_add_class(gtk_widget_get_style_context(dev_title), "fx-page-title");
    gtk_label_set_xalign(GTK_LABEL(dev_title), 0.0f);
    gtk_box_pack_start(GTK_BOX(dev_box), dev_title, FALSE, FALSE, 0);

    GtkWidget* dev_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(dev_card), "fx-card");

    pref_js_check = gtk_check_button_new_with_label(tr_full("启用 JavaScript", "啟用 JavaScript", "Enable JavaScript"));
    pref_webgl_check = gtk_check_button_new_with_label(tr_full("启用 WebGL", "啟用 WebGL", "Enable WebGL"));
    pref_smooth_scroll_check = gtk_check_button_new_with_label(tr_full("启用平滑滚动", "啟用平滑捲動", "Enable smooth scrolling"));
    pref_auto_images_check = gtk_check_button_new_with_label(tr_full("自动加载网页图片", "自動載入網頁圖片", "Automatically load images"));
    pref_page_cache_check = gtk_check_button_new_with_label(tr_full("启用页面往返缓存", "啟用頁面往返快取", "Enable back-forward page cache"));
    pref_webaudio_check = gtk_check_button_new_with_label(tr_full("启用 WebAudio 音频引擎", "啟用 WebAudio 音訊引擎", "Enable WebAudio"));
    pref_inspector_check = gtk_check_button_new_with_label(tr_full("启用网页右键“检查元素”", "啟用網頁右鍵「檢查元素」", "Enable Inspect Element in context menu"));
    pref_sniffer_check = gtk_check_button_new_with_label(tr_full("启用网页资源嗅探", "啟用網頁資源嗅探", "Enable resource sniffer"));

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_js_check), javascript_enabled);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_webgl_check), webgl_enabled);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_smooth_scroll_check), smooth_scrolling_enabled);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_auto_images_check), auto_load_images);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_page_cache_check), page_cache_enabled);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_webaudio_check), webaudio_enabled);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_inspector_check), developer_extras_enabled);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_sniffer_check), resource_sniffer_enabled);

    auto on_adv_toggle = G_CALLBACK(+[](GtkToggleButton*, gpointer) {
        if (!pref_syncing_ui) update_pref_action_bars_visibility();
    });
    g_signal_connect(pref_js_check, "toggled", on_adv_toggle, NULL);
    g_signal_connect(pref_webgl_check, "toggled", on_adv_toggle, NULL);
    g_signal_connect(pref_smooth_scroll_check, "toggled", on_adv_toggle, NULL);
    g_signal_connect(pref_auto_images_check, "toggled", on_adv_toggle, NULL);
    g_signal_connect(pref_page_cache_check, "toggled", on_adv_toggle, NULL);
    g_signal_connect(pref_webaudio_check, "toggled", on_adv_toggle, NULL);
    g_signal_connect(pref_inspector_check, "toggled", on_adv_toggle, NULL);
    g_signal_connect(pref_sniffer_check, "toggled", on_adv_toggle, NULL);

    gtk_box_pack_start(GTK_BOX(dev_card), pref_js_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_card), pref_webgl_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_card), pref_smooth_scroll_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_card), pref_auto_images_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_card), pref_page_cache_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_card), pref_webaudio_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_card), pref_inspector_check, FALSE, FALSE, 0);

    pref_auto_clear_cache_check = gtk_check_button_new_with_label(tr_full("重启自动删除网页缓存", "重啟自動刪除網頁快取", "Auto-clear web cache on restart"));
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(pref_auto_clear_cache_check), auto_clear_cache_on_exit);
    g_signal_connect(pref_auto_clear_cache_check, "toggled", on_adv_toggle, NULL);

    gtk_box_pack_start(GTK_BOX(dev_card), pref_sniffer_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_card), pref_auto_clear_cache_check, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dev_box), dev_card, FALSE, FALSE, 0);

    pref_dev_action_bar = create_pref_action_bar(G_CALLBACK(+[](GtkWidget*, gpointer) {
        if (pref_js_check) javascript_enabled = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_js_check));
        if (pref_webgl_check) webgl_enabled = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_webgl_check));
        if (pref_smooth_scroll_check) smooth_scrolling_enabled = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_smooth_scroll_check));
        if (pref_auto_images_check) auto_load_images = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_auto_images_check));
        if (pref_page_cache_check) page_cache_enabled = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_page_cache_check));
        if (pref_webaudio_check) webaudio_enabled = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_webaudio_check));
        if (pref_inspector_check) developer_extras_enabled = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_inspector_check));
        if (pref_sniffer_check) resource_sniffer_enabled = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_sniffer_check));
        if (pref_auto_clear_cache_check) auto_clear_cache_on_exit = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(pref_auto_clear_cache_check));
        save_settings();
        apply_sniffer_user_scripts();
        apply_web_settings_to_all_tabs(false);
        update_navigation_state();
        update_pref_action_bars_visibility();
        update_status_text(tr_full("高级设置已应用", "進階設定已套用", "Advanced settings applied"), TRUE);
    }));
    gtk_box_pack_start(GTK_BOX(dev_box), pref_dev_action_bar, FALSE, FALSE, 0);
    gtk_stack_add_named(GTK_STACK(preferences_stack), dev_box, "developer");

    // --- 分类 4: 历史记录 ---
    GtkWidget* scroll_hist = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_vexpand(scroll_hist, TRUE);
    history_store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN, G_TYPE_INT);
    GtkWidget* tree_hist = create_record_tree(history_store);
    g_object_unref(history_store);
    gtk_container_add(GTK_CONTAINER(scroll_hist), tree_hist);
    gtk_stack_add_named(GTK_STACK(preferences_stack), scroll_hist, "history");

    // --- 分类 5: 书签 ---
    GtkWidget* scroll_bm = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_vexpand(scroll_bm, TRUE);
    bookmark_store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN, G_TYPE_INT);
    GtkWidget* tree_bm = create_record_tree(bookmark_store);
    g_object_unref(bookmark_store);
    gtk_container_add(GTK_CONTAINER(scroll_bm), tree_bm);
    gtk_stack_add_named(GTK_STACK(preferences_stack), scroll_bm, "bookmarks");

    // --- 子页面: Cookies 管理 ---
    GtkWidget* scroll_ck_page = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_vexpand(scroll_ck_page, TRUE);
    cookie_store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN, G_TYPE_INT);
    GtkWidget* tree_ck_page = create_record_tree(
        cookie_store,
        tr_full("域名", "網域", "Domain"),
        tr_full("Cookie 名称", "Cookie 名稱", "Cookie Name"),
        tr_full("路径与值", "路徑與值", "Path & Value"),
        nullptr);
    g_object_unref(cookie_store);
    gtk_container_add(GTK_CONTAINER(scroll_ck_page), tree_ck_page);
    gtk_stack_add_named(GTK_STACK(preferences_stack), scroll_ck_page, "cookies");

    // --- 子页面: 网站权限管理 ---
    GtkWidget* perm_page_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_vexpand(perm_page_box, TRUE);

    GtkWidget* perm_quick_bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget* perm_allow_all_btn = gtk_button_new_with_label(tr_full("全部允许", "全部允許", "Allow all"));
    GtkWidget* perm_deny_all_btn = gtk_button_new_with_label(tr_full("全部拒绝", "全部拒絕", "Deny all"));
    GtkWidget* perm_clear_all_btn = gtk_button_new_with_label(tr_full("清空权限记录", "清空權限記錄", "Clear all"));
    gtk_widget_set_can_focus(perm_allow_all_btn, FALSE);
    gtk_widget_set_can_focus(perm_deny_all_btn, FALSE);
    gtk_widget_set_can_focus(perm_clear_all_btn, FALSE);

    auto set_all_perm_cb = G_CALLBACK(+[](GtkWidget*, gpointer data) {
        if (permission_list.empty()) return;
        const char* decision = static_cast<const char*>(data);
        std::string ts = now_time_string();
        for (auto& item : permission_list) { item.decision = decision; item.time = ts; }
        save_permissions();
        refresh_permission_ui();
        update_status_text(strcmp(decision, "allow") == 0
            ? tr_full("已将所有权限记录设为允许", "已將所有權限記錄設為允許", "All permissions set to Allow")
            : tr_full("已将所有权限记录设为拒绝", "已將所有權限記錄設為拒絕", "All permissions set to Deny"), TRUE);
    });
    g_signal_connect(perm_allow_all_btn, "clicked", set_all_perm_cb, (gpointer)"allow");
    g_signal_connect(perm_deny_all_btn, "clicked", set_all_perm_cb, (gpointer)"deny");

    g_signal_connect(perm_clear_all_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        permission_list.clear();
        save_permissions();
        refresh_permission_ui();
        update_status_text(tr_full("已清空所有网站权限记录", "已清空所有網站權限記錄", "All site permissions cleared"), TRUE);
    }), NULL);

    gtk_box_pack_start(GTK_BOX(perm_quick_bar), perm_allow_all_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(perm_quick_bar), perm_deny_all_btn, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(perm_quick_bar), perm_clear_all_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(perm_page_box), perm_quick_bar, FALSE, FALSE, 0);

    GtkWidget* scroll_perm_page = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_vexpand(scroll_perm_page, TRUE);
    perm_store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN, G_TYPE_INT);
    GtkWidget* tree_perm_page = create_record_tree(
        perm_store,
        tr_full("网站与权限", "網站與權限", "Site & Permission"),
        tr_full("状态与次数", "狀態與次數", "Status & Hits"),
        tr_full("更新时间", "更新時間", "Updated Time"),
        G_CALLBACK(+[](GtkTreeView* tree, GtkTreePath* tpath, GtkTreeViewColumn*, gpointer) {
            GtkTreeModel* model = gtk_tree_view_get_model(tree);
            GtkTreeIter iter;
            if (model && tpath && gtk_tree_model_get_iter(model, &iter, tpath)) {
                gint idx = -1;
                gtk_tree_model_get(model, &iter, REC_INDEX, &idx, -1);
                if (idx >= 0 && idx < (gint)permission_list.size()) {
                    permission_list[idx].decision = (permission_list[idx].decision == "allow") ? "deny" : "allow";
                    permission_list[idx].time = now_time_string();
                    save_permissions();
                    refresh_permission_ui();
                    update_status_text(tr_full("已切换网站权限状态", "已切換網站權限狀態", "Site permission toggled"), TRUE);
                }
            }
        }));
    g_object_unref(perm_store);
    gtk_container_add(GTK_CONTAINER(scroll_perm_page), tree_perm_page);
    gtk_box_pack_start(GTK_BOX(perm_page_box), scroll_perm_page, TRUE, TRUE, 0);
    gtk_stack_add_named(GTK_STACK(preferences_stack), perm_page_box, "permissions");

    // --- 分类 6: 关于（首次点进“关于”时再按需构建） ---
    GtkWidget* about_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_stack_add_named(GTK_STACK(preferences_stack), about_box, "about");

    g_signal_connect(preferences_sidebar, "row-selected", G_CALLBACK(+[](GtkListBox*, GtkListBoxRow* row, gpointer) {
        if (!row || !preferences_stack || pref_navigating_history) return;
        int idx = gtk_list_box_row_get_index(row);
        const char* name = "general";
        if (idx == 1) name = "home";
        else if (idx == 2) name = "search";
        else if (idx == 3) name = "privacy";
        else if (idx == 4) name = "developer";
        else if (idx == 5) name = "about";
        open_preferences_tab(name);
    }), NULL);

    g_signal_connect(preferences_page, "destroy", G_CALLBACK(+[](GtkWidget*, gpointer) {
        if (cookie_fetch_cancellable) {
            g_cancellable_cancel(cookie_fetch_cancellable);
            g_object_unref(cookie_fetch_cancellable);
            cookie_fetch_cancellable = nullptr;
        }

        preferences_page = nullptr;
        preferences_sidebar = nullptr;
        preferences_stack = nullptr;
        pref_right_scroll = nullptr;
        pref_data_toolbar = nullptr;
        pref_theme_combo = nullptr;
        pref_lang_combo = nullptr;
        pref_zoom_scale = nullptr;
        pref_download_dir_entry = nullptr;
        pref_gen_action_bar = nullptr;
        pref_home_bg_combo = nullptr;
        pref_home_wp_title_lbl = nullptr;
        pref_home_wp_row = nullptr;
        pref_home_wp_label = nullptr;
        pref_home_wp_btn = nullptr;
        pref_home_wp_del_btn = nullptr;
        pref_home_preview_da = nullptr;
        if (pref_home_preview_pixbuf) {
            g_object_unref(pref_home_preview_pixbuf);
            pref_home_preview_pixbuf = nullptr;
        }
        pref_home_preview_loaded_file.clear();
        pref_home_opacity_scale = nullptr;
        pref_home_bookmarks_check = nullptr;
        pref_home_action_bar = nullptr;
        pref_search_combo = nullptr;
        pref_search_list_box = nullptr;
        pref_custom_search_name_entry = nullptr;
        pref_custom_search_url_entry = nullptr;
        pref_add_se_btn = nullptr;
        pref_srch_action_bar = nullptr;
        pref_cookie_combo = nullptr;
        pref_media_check = nullptr;
        pref_tls_check = nullptr;
        pref_ad_check = nullptr;
        pref_ad_buf = nullptr;
        pref_priv_action_bar = nullptr;
        pref_js_check = nullptr;
        pref_webgl_check = nullptr;
        pref_smooth_scroll_check = nullptr;
        pref_auto_images_check = nullptr;
        pref_page_cache_check = nullptr;
        pref_webaudio_check = nullptr;
        pref_inspector_check = nullptr;
        pref_sniffer_check = nullptr;
        pref_auto_clear_cache_check = nullptr;
        pref_dev_action_bar = nullptr;
        adblock_status_lbl = nullptr;
        history_store = bookmark_store = cookie_store = perm_store = nullptr;
        clear_cached_cookies();
        pref_perm_policy_combo = nullptr;
        pref_back_to_privacy_btn = nullptr;
        record_selection_columns.clear();
        record_multi_button = record_select_all_button = record_invert_button = record_delete_button = record_copy_button = nullptr;
        pref_any_dirty = false;
        pref_history_loaded = false;
        pref_bookmarks_loaded = false;
        pref_cookies_loaded = false;
        pref_perms_loaded = false;
        pref_back_stack.clear();
        pref_forward_stack.clear();
        pref_current_page = "general";
    }), NULL);

    gtk_widget_show_all(preferences_page);
    set_record_multi_mode(false);

    int page = gtk_notebook_append_page(GTK_NOTEBOOK(notebook), preferences_page, NULL);
    gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), page);

    pref_navigating_history = true;
    switch_pref_subpage(normalize_section(section_name));
    pref_navigating_history = false;
    pref_back_stack.clear();
    pref_forward_stack.clear();
}

void on_main_window_destroy(GtkWidget*, gpointer) {
    if (status_hide_timer > 0) {
        g_source_remove(status_hide_timer);
        status_hide_timer = 0;
    }
    if (resize_timer_id > 0) {
        g_source_remove(resize_timer_id);
        resize_timer_id = 0;
    }
    if (cookie_fetch_cancellable) {
        g_cancellable_cancel(cookie_fetch_cancellable);
        g_object_unref(cookie_fetch_cancellable);
        cookie_fetch_cancellable = nullptr;
    }
    auto dls = active_cli_downloads;
    for (const auto& item : dls) {
        if (item->wk_download) {
            webkit_download_cancel(item->wk_download);
            g_object_unref(item->wk_download);
            item->wk_download = nullptr;
        }
    }
    active_cli_downloads.clear();
    for (auto& p : pending_perm_queue) {
        if (p.request) {
            webkit_permission_request_deny(p.request);
            g_object_unref(p.request);
        }
    }
    pending_perm_queue.clear();
    clear_cached_cookies();
    gtk_main_quit();
}

void build_ui(GtkWidget* window) {
    mkdir("/data/data/com.termux/files/home/.config", 0777);
    mkdir("/data/data/com.termux/files/home/.config/WebBrowser", 0777);
    mkdir(base_dir.c_str(), 0777);
    mkdir((base_dir + "/history").c_str(), 0777);
    mkdir((base_dir + "/bookmarks").c_str(), 0777);
    mkdir((base_dir + "/adblock").c_str(), 0777);
    mkdir((base_dir + "/permissions").c_str(), 0777);
    mkdir((base_dir + "/home").c_str(), 0777);
    mkdir((base_dir + "/cookies").c_str(), 0777);
    mkdir((base_dir + "/cache").c_str(), 0777);

    load_custom_search_engines();
    load_settings();
    if (auto_clear_cache_on_exit) {
        clear_dir_contents(base_dir + "/cache");
    }
    ensure_dir_recursive(download_dir);
    apply_app_theme();
    read_records(history_file, history_list);
    read_records(bookmark_file, bookmark_list);
    load_permissions();

    g_chmod(base_dir.c_str(), 0755);
    {
        std::string hsts_db = base_dir + "/hsts-storage.db";
        if (g_file_test(hsts_db.c_str(), G_FILE_TEST_EXISTS)) {
            g_chmod(hsts_db.c_str(), 0644);
        }
        g_unlink((hsts_db + "-wal").c_str());
        g_unlink((hsts_db + "-shm").c_str());
        g_unlink((hsts_db + "-journal").c_str());
    }
    data_manager = webkit_website_data_manager_new(
        "base-data-directory", base_dir.c_str(),
        "base-cache-directory", (base_dir + "/cache").c_str(),
        NULL
    );

    webkit_website_data_manager_set_network_proxy_settings(data_manager, WEBKIT_NETWORK_PROXY_MODE_NO_PROXY, NULL);

    cookie_manager = webkit_website_data_manager_get_cookie_manager(data_manager);
    webkit_cookie_manager_set_persistent_storage(
        cookie_manager,
        (base_dir + "/cookies/cookies.sqlite").c_str(),
        WEBKIT_COOKIE_PERSISTENT_STORAGE_SQLITE
    );
    apply_privacy_and_security_policies();

    mkdir((base_dir + "/favicons").c_str(), 0777);
    web_context = webkit_web_context_new_with_website_data_manager(data_manager);
    webkit_web_context_set_favicon_database_directory(web_context, (base_dir + "/favicons").c_str());
    g_signal_connect(web_context, "download-started", G_CALLBACK(on_download_started), NULL);

    user_content_manager = webkit_user_content_manager_new();
    webkit_user_content_manager_register_script_message_handler(user_content_manager, "wb_save_data_url");
    webkit_user_content_manager_register_script_message_handler(user_content_manager, "wb_sniffed_resources");
    g_signal_connect(user_content_manager, "script-message-received::wb_sniffed_resources",
        G_CALLBACK(+[](WebKitUserContentManager*, WebKitJavascriptResult* js_result, gpointer) {
            if (!resource_sniffer_enabled || !js_result || !notebook || !GTK_IS_NOTEBOOK(notebook)) return;
            JSCValue* val = webkit_javascript_result_get_js_value(js_result);
            if (!val || !jsc_value_is_string(val)) return;
            gchar* json_str = jsc_value_to_string(val);
            if (!json_str) return;
            std::string s(json_str);
            g_free(json_str);

            auto extract_str = [&](const std::string& obj, const std::string& key, size_t start_pos, size_t& out_end) -> std::string {
                std::string pat = "\"" + key + "\":\"";
                size_t p = obj.find(pat, start_pos);
                if (p == std::string::npos) return "";
                p += pat.size();
                std::string res;
                while (p < obj.size()) {
                    char c = obj[p++];
                    if (c == '\\' && p < obj.size()) {
                        res.push_back(obj[p++]);
                    } else if (c == '"') {
                        break;
                    } else {
                        res.push_back(c);
                    }
                }
                out_end = p;
                return res;
            };

            size_t pos = 0;
            std::string page_url = extract_str(s, "pageUrl", 0, pos);
            if (page_url.empty()) return;

            WebKitWebView* target_wv = nullptr;
            const int n = gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook));
            for (int i = 0; i < n; ++i) {
                GtkWidget* page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), i);
                GtkWidget* wv_w = get_webview_from_page(page);
                if (wv_w && WEBKIT_IS_WEB_VIEW(wv_w)) {
                    const gchar* cur = webkit_web_view_get_uri(WEBKIT_WEB_VIEW(wv_w));
                    if (cur && page_url == cur) {
                        target_wv = WEBKIT_WEB_VIEW(wv_w);
                        break;
                    }
                }
            }
            if (!target_wv) return;

            while (pos < s.size()) {
                size_t u_end = 0;
                std::string u = extract_str(s, "url", pos, u_end);
                if (u.empty()) break;
                size_t k_end = 0;
                std::string k = extract_str(s, "kind", u_end, k_end);
                record_sniffed_resource(target_wv, u, k, 0);
                pos = std::max(u_end, k_end);
            }
        }), NULL);
    g_signal_connect(user_content_manager, "script-message-received::wb_save_data_url",
        G_CALLBACK(+[](WebKitUserContentManager*, WebKitJavascriptResult* js_result, gpointer) {
            if (!js_result) return;
            JSCValue* val = webkit_javascript_result_get_js_value(js_result);
            if (!val || !jsc_value_is_string(val)) return;
            gchar* data_url = jsc_value_to_string(val);
            if (data_url) {
                save_data_image_uri(data_url);
                g_free(data_url);
            }
        }), NULL);
    webkit_user_content_manager_register_script_message_handler(user_content_manager, "wb_page_loaded");
    g_signal_connect(user_content_manager, "script-message-received::wb_page_loaded",
        G_CALLBACK(+[](WebKitUserContentManager*, WebKitJavascriptResult* js_result, gpointer) {
            if (!js_result || !notebook || !GTK_IS_NOTEBOOK(notebook)) return;
            JSCValue* val = webkit_javascript_result_get_js_value(js_result);
            if (!val || !jsc_value_is_string(val)) return;
            gchar* loaded_uri = jsc_value_to_string(val);
            if (!loaded_uri) return;
            const int n = gtk_notebook_get_n_pages(GTK_NOTEBOOK(notebook));
            for (int i = 0; i < n; ++i) {
                GtkWidget* page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(notebook), i);
                GtkWidget* wv_widget = get_webview_from_page(page);
                if (!wv_widget || !WEBKIT_IS_WEB_VIEW(wv_widget)) continue;
                WebKitWebView* wv = WEBKIT_WEB_VIEW(wv_widget);
                const gchar* cur_uri = webkit_web_view_get_uri(wv);
                if (cur_uri && strcmp(cur_uri, loaded_uri) == 0 && !is_webview_visually_finished(wv)) {
                    set_webview_visually_finished(wv, true);
                    set_webview_max_progress(wv, 1.0);
                    if (wv_widget == get_current_webview()) {
                        if (progress_bar && GTK_IS_WIDGET(progress_bar)) {
                            gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), 1.0);
                            g_timeout_add(220, hide_progress_if_idle, NULL);
                        }
                        update_status_text(tr_full("完成", "完成", "Done"), TRUE);
                    }
                }
            }
            g_free(loaded_uri);
        }), NULL);
    apply_sniffer_user_scripts();
    content_filter_store = webkit_user_content_filter_store_new((base_dir + "/adblock").c_str());
    load_adblock_rules();
    apply_adblock_rules();

    GtkWidget* vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    main_window = window;

    // 1. Firefox 风格顶部标签栏
    tab_strip_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(tab_strip_scroll), GTK_POLICY_AUTOMATIC, GTK_POLICY_NEVER);
    gtk_style_context_add_class(gtk_widget_get_style_context(tab_strip_scroll), "tab-strip");
    tab_bar_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
    gtk_container_add(GTK_CONTAINER(tab_strip_scroll), tab_bar_box);
    gtk_box_pack_start(GTK_BOX(vbox), tab_strip_scroll, FALSE, FALSE, 0);

    // 2. Firefox 风格导航栏：后退 前进 刷新 | 地址栏 | 收藏 | 书签 | 历史 | 设置
    nav_toolbar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_style_context_add_class(gtk_widget_get_style_context(nav_toolbar), "nav-toolbar");

    btn_back = gtk_button_new();
    gtk_container_add(GTK_CONTAINER(btn_back), create_vector_icon(ICON_BACK, 18));
    btn_forward = gtk_button_new();
    gtk_container_add(GTK_CONTAINER(btn_forward), create_vector_icon(ICON_FORWARD, 18));
    btn_refresh = gtk_button_new();
    icon_refresh = create_vector_icon(ICON_REFRESH, 18);
    gtk_container_add(GTK_CONTAINER(btn_refresh), icon_refresh);
    gtk_button_set_relief(GTK_BUTTON(btn_back), GTK_RELIEF_NONE);
    gtk_button_set_relief(GTK_BUTTON(btn_forward), GTK_RELIEF_NONE);
    gtk_button_set_relief(GTK_BUTTON(btn_refresh), GTK_RELIEF_NONE);
    gtk_widget_set_can_focus(btn_back, FALSE);
    gtk_widget_set_can_focus(btn_forward, FALSE);
    gtk_widget_set_can_focus(btn_refresh, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_back), "flat");
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_forward), "flat");
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_refresh), "flat");

    url_entry = gtk_entry_new();
    gtk_entry_set_width_chars(GTK_ENTRY(url_entry), 8);
    gtk_widget_set_hexpand(url_entry, TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(url_entry), "omnibox");

    btn_bookmark = gtk_button_new();
    icon_bookmark = create_vector_icon(ICON_STAR_OUTLINE, 18);
    gtk_container_add(GTK_CONTAINER(btn_bookmark), icon_bookmark);
    gtk_button_set_relief(GTK_BUTTON(btn_bookmark), GTK_RELIEF_NONE);
    gtk_widget_set_can_focus(btn_bookmark, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_bookmark), "flat");

    btn_bookmarks_menu = gtk_menu_button_new();
    gtk_container_add(GTK_CONTAINER(btn_bookmarks_menu), create_vector_icon(ICON_BOOKMARKS, 18));
    gtk_button_set_relief(GTK_BUTTON(btn_bookmarks_menu), GTK_RELIEF_NONE);
    gtk_widget_set_can_focus(btn_bookmarks_menu, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_bookmarks_menu), "flat");

    btn_history_menu = gtk_menu_button_new();
    gtk_container_add(GTK_CONTAINER(btn_history_menu), create_vector_icon(ICON_HISTORY, 18));
    gtk_button_set_relief(GTK_BUTTON(btn_history_menu), GTK_RELIEF_NONE);
    gtk_widget_set_can_focus(btn_history_menu, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_history_menu), "flat");

    btn_settings = gtk_button_new();
    gtk_container_add(GTK_CONTAINER(btn_settings), create_vector_icon(ICON_SETTINGS, 18));
    gtk_button_set_relief(GTK_BUTTON(btn_settings), GTK_RELIEF_NONE);
    gtk_widget_set_can_focus(btn_settings, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_settings), "flat");

    g_signal_connect(url_entry, "focus-in-event", G_CALLBACK(on_url_entry_focus_in), NULL);
    g_signal_connect(url_entry, "focus-out-event", G_CALLBACK(on_url_entry_focus_out), NULL);
    g_signal_connect(url_entry, "populate-popup", G_CALLBACK(on_url_entry_populate_popup), NULL);

    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_back, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_forward, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_refresh, FALSE, FALSE, 0);
    btn_sniffer_menu = gtk_menu_button_new();
    gtk_container_add(GTK_CONTAINER(btn_sniffer_menu), create_vector_icon(ICON_DOWNLOAD, 18));
    gtk_button_set_relief(GTK_BUTTON(btn_sniffer_menu), GTK_RELIEF_NONE);
    gtk_widget_set_can_focus(btn_sniffer_menu, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_sniffer_menu), "flat");
    gtk_widget_show_all(btn_sniffer_menu);
    gtk_widget_set_no_show_all(btn_sniffer_menu, TRUE);
    gtk_widget_set_visible(btn_sniffer_menu, resource_sniffer_enabled);

    gtk_box_pack_start(GTK_BOX(nav_toolbar), url_entry, TRUE, TRUE, 4);
    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_sniffer_menu, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_bookmark, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_bookmarks_menu, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_history_menu, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(nav_toolbar), btn_settings, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), nav_toolbar, FALSE, FALSE, 0);

    // 书签弹出面板
    bm_popover = gtk_popover_new(btn_bookmarks_menu);
    gtk_widget_set_size_request(bm_popover, 340, 320);
    GtkWidget* bm_pop_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(bm_pop_box), 10);
    GtkWidget* bm_pop_header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    bm_popover_title = gtk_label_new(tr_full("书签", "書籤", "Bookmarks"));
    gtk_widget_set_halign(bm_popover_title, GTK_ALIGN_START);
    bm_popover_manage_btn = gtk_button_new_with_label(tr_full("打开书签管理", "開啟書籤管理", "Open Bookmarks Manager"));
    gtk_box_pack_start(GTK_BOX(bm_pop_header), bm_popover_title, TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(bm_pop_header), bm_popover_manage_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(bm_pop_box), bm_pop_header, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(bm_pop_box), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL), FALSE, FALSE, 0);

    GtkWidget* bm_pop_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(bm_pop_scroll), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(bm_pop_scroll, TRUE);
    bm_popover_listbox = gtk_list_box_new();
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(bm_popover_listbox), GTK_SELECTION_NONE);
    gtk_container_add(GTK_CONTAINER(bm_pop_scroll), bm_popover_listbox);
    gtk_box_pack_start(GTK_BOX(bm_pop_box), bm_pop_scroll, TRUE, TRUE, 0);
    gtk_widget_show_all(bm_pop_box);
    gtk_container_add(GTK_CONTAINER(bm_popover), bm_pop_box);
    gtk_menu_button_set_popover(GTK_MENU_BUTTON(btn_bookmarks_menu), bm_popover);

    g_signal_connect(bm_popover, "show", G_CALLBACK(+[](GtkWidget*, gpointer) {
        rebuild_bookmark_popover_ui();
    }), NULL);
    g_signal_connect(bm_popover_manage_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        if (bm_popover) gtk_widget_hide(bm_popover);
        open_preferences_tab("bookmarks");
    }), NULL);

    // 资源嗅探弹出面板
    sniffer_popover = gtk_popover_new(btn_sniffer_menu);
    gtk_widget_set_size_request(sniffer_popover, 380, 360);
    GtkWidget* sniffer_pop_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(sniffer_pop_box), 10);
    GtkWidget* sniffer_pop_header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    sniffer_popover_title = gtk_label_new(tr_full("资源嗅探", "資源嗅探", "Resource Sniffer"));
    gtk_widget_set_halign(sniffer_popover_title, GTK_ALIGN_START);
    sniffer_popover_refresh_btn = gtk_button_new();
    gtk_container_add(GTK_CONTAINER(sniffer_popover_refresh_btn), create_vector_icon(ICON_REFRESH, 14));
    gtk_button_set_relief(GTK_BUTTON(sniffer_popover_refresh_btn), GTK_RELIEF_NONE);
    gtk_widget_set_can_focus(sniffer_popover_refresh_btn, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(sniffer_popover_refresh_btn), "flat");
    gtk_widget_set_tooltip_text(sniffer_popover_refresh_btn, tr_full("刷新嗅探列表", "重新整理嗅探列表", "Refresh sniffed resources"));
    gtk_box_pack_start(GTK_BOX(sniffer_pop_header), sniffer_popover_title, TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(sniffer_pop_header), sniffer_popover_refresh_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sniffer_pop_box), sniffer_pop_header, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sniffer_pop_box), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL), FALSE, FALSE, 0);

    GtkWidget* sniffer_pop_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(sniffer_pop_scroll), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(sniffer_pop_scroll, TRUE);
    sniffer_popover_listbox = gtk_list_box_new();
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(sniffer_popover_listbox), GTK_SELECTION_NONE);
    gtk_container_add(GTK_CONTAINER(sniffer_pop_scroll), sniffer_popover_listbox);
    gtk_box_pack_start(GTK_BOX(sniffer_pop_box), sniffer_pop_scroll, TRUE, TRUE, 0);
    gtk_widget_show_all(sniffer_pop_box);
    gtk_container_add(GTK_CONTAINER(sniffer_popover), sniffer_pop_box);
    gtk_menu_button_set_popover(GTK_MENU_BUTTON(btn_sniffer_menu), sniffer_popover);

    g_signal_connect(sniffer_popover, "show", G_CALLBACK(+[](GtkWidget*, gpointer) {
        rebuild_sniffer_popover_ui();
    }), NULL);
    g_signal_connect(sniffer_popover_refresh_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        GtkWidget* wv = get_current_webview();
        if (wv) run_dom_sniffer_script(WEBKIT_WEB_VIEW(wv));
        rebuild_sniffer_popover_ui();
    }), NULL);

    // 历史记录弹出面板
    hist_popover = gtk_popover_new(btn_history_menu);
    gtk_widget_set_size_request(hist_popover, 340, 320);
    GtkWidget* hist_pop_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(hist_pop_box), 10);
    GtkWidget* hist_pop_header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    hist_popover_title = gtk_label_new(tr_full("历史记录", "歷史記錄", "History"));
    gtk_widget_set_halign(hist_popover_title, GTK_ALIGN_START);
    hist_popover_manage_btn = gtk_button_new_with_label(tr_full("打开历史管理", "開啟歷史管理", "Open History Manager"));
    gtk_box_pack_start(GTK_BOX(hist_pop_header), hist_popover_title, TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(hist_pop_header), hist_popover_manage_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hist_pop_box), hist_pop_header, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hist_pop_box), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL), FALSE, FALSE, 0);

    GtkWidget* hist_pop_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(hist_pop_scroll), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand(hist_pop_scroll, TRUE);
    hist_popover_listbox = gtk_list_box_new();
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(hist_popover_listbox), GTK_SELECTION_NONE);
    gtk_container_add(GTK_CONTAINER(hist_pop_scroll), hist_popover_listbox);
    gtk_box_pack_start(GTK_BOX(hist_pop_box), hist_pop_scroll, TRUE, TRUE, 0);
    gtk_widget_show_all(hist_pop_box);
    gtk_container_add(GTK_CONTAINER(hist_popover), hist_pop_box);
    gtk_menu_button_set_popover(GTK_MENU_BUTTON(btn_history_menu), hist_popover);

    g_signal_connect(hist_popover, "show", G_CALLBACK(+[](GtkWidget*, gpointer) {
        rebuild_history_popover_ui();
    }), NULL);
    g_signal_connect(hist_popover_manage_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        if (hist_popover) gtk_widget_hide(hist_popover);
        open_preferences_tab("history");
    }), NULL);

    g_signal_connect(btn_settings, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        open_preferences_tab("general");
    }), NULL);

    // 3. 进度条
    progress_bar = gtk_progress_bar_new();
    gtk_widget_set_size_request(progress_bar, -1, 3);
    gtk_widget_set_no_show_all(progress_bar, TRUE);
    gtk_widget_hide(progress_bar);
    gtk_box_pack_start(GTK_BOX(vbox), progress_bar, FALSE, FALSE, 0);

    // 4. 主内容容器
    GtkWidget* overlay = gtk_overlay_new();
    gtk_box_pack_start(GTK_BOX(vbox), overlay, TRUE, TRUE, 0);

    notebook = gtk_notebook_new();
    gtk_notebook_set_show_tabs(GTK_NOTEBOOK(notebook), FALSE);
    gtk_notebook_set_show_border(GTK_NOTEBOOK(notebook), FALSE);
    gtk_container_add(GTK_CONTAINER(overlay), notebook);

    status_overlay = gtk_label_new("");
    gtk_widget_set_halign(status_overlay, GTK_ALIGN_START);
    gtk_widget_set_valign(status_overlay, GTK_ALIGN_END);

    GtkCssProvider* css = gtk_css_provider_new();
    gtk_css_provider_load_from_data(css,
        "label { background-color: rgba(50, 50, 50, 0.8); color: white; padding: 4px 8px; border-radius: 4px; font-size: 12px; }", -1, NULL);
    gtk_style_context_add_provider(gtk_widget_get_style_context(status_overlay), GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_USER);
    g_object_unref(css);

    gtk_widget_set_margin_start(status_overlay, 10);
    gtk_widget_set_margin_bottom(status_overlay, 10);
    gtk_widget_set_no_show_all(status_overlay, TRUE);
    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), status_overlay);
    gtk_widget_hide(status_overlay);

    // 网页权限请求悬浮卡片（内嵌控件悬浮窗，替代独立弹窗）
    perm_overlay_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_style_context_add_class(gtk_widget_get_style_context(perm_overlay_card), "fx-card");
    gtk_widget_set_halign(perm_overlay_card, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(perm_overlay_card, GTK_ALIGN_START);
    gtk_widget_set_margin_top(perm_overlay_card, 12);
    gtk_widget_set_size_request(perm_overlay_card, 380, -1);

    perm_overlay_title = gtk_label_new(tr_full("网站权限请求", "網站權限請求", "Website Permission Request"));
    gtk_style_context_add_class(gtk_widget_get_style_context(perm_overlay_title), "fx-section-title");
    gtk_label_set_xalign(GTK_LABEL(perm_overlay_title), 0.0f);

    perm_overlay_msg = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(perm_overlay_msg), 0.0f);
    gtk_label_set_line_wrap(GTK_LABEL(perm_overlay_msg), TRUE);

    perm_overlay_remember = gtk_check_button_new_with_label(tr_full("记住此网站的决定", "記住此網站的決定", "Remember this decision for this site"));
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(perm_overlay_remember), TRUE);

    GtkWidget* perm_ov_btns = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_halign(perm_ov_btns, GTK_ALIGN_END);
    GtkWidget* perm_deny_btn = gtk_button_new_with_label(tr_full("拒绝", "拒絕", "Deny"));
    GtkWidget* perm_allow_btn = gtk_button_new_with_label(tr_full("允许", "允許", "Allow"));
    gtk_widget_set_can_focus(perm_deny_btn, FALSE);
    gtk_widget_set_can_focus(perm_allow_btn, FALSE);
    gtk_style_context_add_class(gtk_widget_get_style_context(perm_allow_btn), "suggested-action");
    g_signal_connect(perm_deny_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        resolve_current_permission_overlay(false);
    }), NULL);
    g_signal_connect(perm_allow_btn, "clicked", G_CALLBACK(+[](GtkWidget*, gpointer) {
        resolve_current_permission_overlay(true);
    }), NULL);
    gtk_box_pack_start(GTK_BOX(perm_ov_btns), perm_deny_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(perm_ov_btns), perm_allow_btn, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(perm_overlay_card), perm_overlay_title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(perm_overlay_card), perm_overlay_msg, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(perm_overlay_card), perm_overlay_remember, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(perm_overlay_card), perm_ov_btns, FALSE, FALSE, 0);
    gtk_widget_show_all(perm_overlay_card);
    gtk_widget_set_no_show_all(perm_overlay_card, TRUE);
    gtk_widget_hide(perm_overlay_card);
    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), perm_overlay_card);

    gtk_container_add(GTK_CONTAINER(window), vbox);

    g_signal_connect(url_entry, "activate", G_CALLBACK(on_url_activate), NULL);
    g_signal_connect(btn_back, "clicked", G_CALLBACK(on_back), NULL);
    g_signal_connect(btn_forward, "clicked", G_CALLBACK(on_forward), NULL);
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(on_refresh), NULL);
    g_signal_connect(btn_bookmark, "clicked", G_CALLBACK(on_bookmark), NULL);
    g_signal_connect(notebook, "switch-page", G_CALLBACK(on_switch_page), NULL);
    g_signal_connect(window, "size-allocate", G_CALLBACK(on_window_size_allocate), NULL);

    apply_ui_language();
    add_home_tab();
}

int main(int argc, char* argv[]) {
    g_setenv("WEBKIT_DISABLE_COMPOSITING_MODE", "1", TRUE);
    g_setenv("WEBKIT_DISABLE_DMABUF_RENDERER", "1", TRUE);
    g_setenv("NO_AT_BRIDGE", "1", TRUE);
    g_setenv("GTK_A11Y", "none", TRUE);

    gtk_init(&argc, &argv);
    if (GtkSettings* gs = gtk_settings_get_default()) {
        g_object_set(gs, "gtk-enable-tooltips", FALSE, "gtk-enable-animations", FALSE, NULL);
    }
    GtkWidget* window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "WebBrowser");
    gtk_window_set_default_size(GTK_WINDOW(window), 1000, 720);
    gtk_widget_set_size_request(window, 320, 240);
    gtk_window_set_resizable(GTK_WINDOW(window), TRUE);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    if (g_file_test(app_icon_path.c_str(), G_FILE_TEST_EXISTS)) {
        gtk_window_set_icon_from_file(GTK_WINDOW(window), app_icon_path.c_str(), NULL);
    }

    g_signal_connect(window, "destroy", G_CALLBACK(on_main_window_destroy), NULL);
    build_ui(window);
    gtk_widget_show_all(window);
    gtk_main();
    return 0;
}