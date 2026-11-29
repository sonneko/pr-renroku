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

    /* 窓をIDで取得（IDはCambalacheで窓に付けた名前） */
    GtkWidget *window = GTK_WIDGET(gtk_builder_get_object(builder, "main_window"));

    /* CSS読み込み（起動時に1回だけの儀式） */
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_path(provider, "./css/style.css");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    /* 窓を出す */
    gtk_window_present(GTK_WINDOW(window));

    /* メインループ：窓が全部閉じるまでイベントを待ち続ける */
    while (g_list_model_get_n_items(gtk_window_get_toplevels()) > 0)
        g_main_context_iteration(NULL, TRUE);

    g_object_unref(builder);
    return 0;
}