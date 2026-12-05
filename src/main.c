#include <gtk/gtk.h>
#include <stdbool.h>
#include <stdio.h>

static void on_menu_clicked(GtkButton *button, gpointer user_data);

//アプリページ
typedef struct {
    GtkStack *stack; //ページの束
    GtkWidget *current; //開いてるページがどれかを表す
    //ここから先にいろんな機能

} AppState;

//時計ページの中のページ
typedef struct {
    GtkStack  *stack;    //clock_stack 
    GtkWidget *current;  //今選ばれてる方のボタン
} ClockState;

int main (int argc, char *argv[]) //なんでargvだけ入れれるようが可変式？
{
    gtk_init();
    GtkBuilder *builder = gtk_builder_new(); //デザインつくるよ～的な？

    GError *error = NULL;
    if (!gtk_builder_add_from_file(builder, "./src/kiroku.ui", &error)) {
        g_printerr("UI読み込み失敗: %s\n", error->message);
        return 1;
    }

    //ID取得群。uiファイルで付けたやつ！
    GtkWidget *window = GTK_WIDGET(gtk_builder_get_object(builder, "main_window"));
    GtkWidget *main_stack = GTK_WIDGET(gtk_builder_get_object(builder, "main_stack"));

    //btn_~はメニューボタンたちのことですよん
    GtkWidget *btn_home = GTK_WIDGET(gtk_builder_get_object(builder, "btn_home"));
    GtkWidget *btn_clock = GTK_WIDGET(gtk_builder_get_object(builder, "btn_clock"));
    GtkWidget *btn_records = GTK_WIDGET(gtk_builder_get_object(builder, "btn_records"));
    GtkWidget *btn_settings = GTK_WIDGET(gtk_builder_get_object(builder, "btn_settings"));
    
    //ページたち
    GtkWidget *home = GTK_WIDGET(gtk_builder_get_object(builder, "home"));
    GtkWidget *clock = GTK_WIDGET(gtk_builder_get_object(builder, "clock"));
    GtkWidget *records = GTK_WIDGET(gtk_builder_get_object(builder, "records"));
    GtkWidget *settings = GTK_WIDGET(gtk_builder_get_object(builder, "settings"));
    //GtkWidget * = GTK_WIDGET(gtk_builder_get_object(builder, ""));

    //時計ページ紐づけ
    GtkWidget *clock_stack = GTK_WIDGET(gtk_builder_get_object(builder, "clock_stack"));
    GtkWidget *btn_mode_clock = GTK_WIDGET(gtk_builder_get_object(builder, "btn_mode_clock"));
    GtkWidget *btn_mode_timer = GTK_WIDGET(gtk_builder_get_object(builder, "btn_mode_timer"));
    GtkWidget *clock_page = GTK_WIDGET(gtk_builder_get_object(builder, "clock_page")); //**notice** clock(gtkbox) -> clock_page(gtkbox) || timer_page(gtkbox)って感じです～
    GtkWidget *timer_page = GTK_WIDGET(gtk_builder_get_object(builder, "timer_page"));


    // CSS読みよ～　長すぎて目が痛くなるわ。
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_path(provider, "./src/css/style.css");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    // 窓を出す！メインウィンドウしかないからこれだけで十分でしょう
    gtk_window_present(GTK_WINDOW(window));

    /*
        ☆アプリメニュ
    */
    AppState app;
    app.stack = GTK_STACK(main_stack);
    app.current = btn_home;
    gtk_widget_add_css_class(btn_home, "open");   // 起動時はホームが光る

    g_object_set_data(G_OBJECT(btn_home),     "page", "home");
    g_object_set_data(G_OBJECT(btn_clock),    "page", "clock");
    g_object_set_data(G_OBJECT(btn_records),  "page", "records");
    g_object_set_data(G_OBJECT(btn_settings), "page", "settings");

    g_signal_connect(btn_home, "clicked", G_CALLBACK(on_menu_clicked), &app);
    g_signal_connect(btn_clock, "clicked", G_CALLBACK(on_menu_clicked), &app);
    g_signal_connect(btn_records, "clicked", G_CALLBACK(on_menu_clicked), &app);
    g_signal_connect(btn_settings, "clicked", G_CALLBACK(on_menu_clicked), &app);

    /*
    アプリメニュ☆
    */

    /*
    ☆時計メニュ
    */
    
    ClockState clock_state;
    clock_state.stack = GTK_STACK(clock_stack);
    clock_state.current = btn_mode_clock;
    gtk_widget_add_css_class(btn_mode_clock, "toggle_open");

    /*
    時計メニュ☆
    */

    // メインループ：窓が全部閉じるまでイベントを待ち続ける
    while (g_list_model_get_n_items(gtk_window_get_toplevels()) > 0)
        g_main_context_iteration(NULL, TRUE);

    g_object_unref(builder); //片づけ
    return 0;
}

static void on_menu_clicked(GtkButton *button, gpointer user_data)
{
    AppState *app = user_data;
    const char *page = g_object_get_data(G_OBJECT(button), "page");
    
    gtk_widget_remove_css_class(app->current, "open"); //前開いていたページの消す
    gtk_widget_add_css_class(GTK_WIDGET(button), "open"); //これにopenつけーる
    app->current = GTK_WIDGET(button);//記録もしっかり
    gtk_stack_set_visible_child_name(app->stack, page); //実際に表示するページ変更
}