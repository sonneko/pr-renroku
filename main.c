#include <gtk/gtk.h>
#include <stdbool.h>
#include <stdio.h>

int main (int argc, char *argv[]) //なんでargvだけ入れれるようが可変式？
{
    gtk_init(&argc, &argv); //gtkの初期化？ argcとargvは何者すかんく？
    GtkBuilder *builder = gtk_builder_new(); //デザインつくるよ～的な？

    GError *error = NULL;
    if (!gtk_builder_add_from_file(builder, "./cambalache/kiroku.ui", &error)) {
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

    
    /* CSS読みよ～　長すぎて目が痛くなるわ。*/
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_path(provider, "./css/style.css");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    /* 窓を出す！メインウィンドウしかないからこれだけで十分でしょう */
    gtk_window_present(GTK_WINDOW(window));

    /* メインループ：窓が全部閉じるまでイベントを待ち続ける */
    while (g_list_model_get_n_items(gtk_window_get_toplevels()) > 0)
        g_main_context_iteration(NULL, TRUE);

    g_object_unref(builder); //片づけ
    return 0;
}