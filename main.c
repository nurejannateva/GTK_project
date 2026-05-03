#include <gtk/gtk.h>
#include <adwaita.h>

// ---------------- GLOBAL STATE ----------------
static GtkWidget *stack;
static GtkWidget *pin_entry;
static GtkWidget *old_pin_entry;
static GtkWidget *new_pin_entry;

static AdwToastOverlay *toast_overlay;

static char *APP_PIN = "1234";

// ---------------- TOAST HELPER ----------------
static void show_toast(const char *message)
{
    AdwToast *toast = adw_toast_new(message);
    adw_toast_overlay_add_toast(toast_overlay, toast);
}

// ---------------- NAVIGATION ----------------
static void open_main(GtkWidget *widget, gpointer data)
{
    const char *entered = gtk_editable_get_text(GTK_EDITABLE(pin_entry));

    if (g_strcmp0(entered, APP_PIN) == 0)
    {
        gtk_stack_set_visible_child_name(GTK_STACK(stack), "main");
    }
    else
    {
        show_toast("Wrong PIN");
    }
}

static void go_lock(GtkWidget *widget, gpointer data)
{
    gtk_stack_set_visible_child_name(GTK_STACK(stack), "lock");
}

static void open_settings(GtkWidget *widget, gpointer data)
{
    gtk_stack_set_visible_child_name(GTK_STACK(stack), "settings");
}

// ---------------- CHANGE PIN ----------------
static void change_pin(GtkWidget *widget, gpointer data)
{
    const char *old_pin = gtk_editable_get_text(GTK_EDITABLE(old_pin_entry));
    const char *new_pin = gtk_editable_get_text(GTK_EDITABLE(new_pin_entry));

    if (g_strcmp0(old_pin, APP_PIN) == 0)
    {
        APP_PIN = g_strdup(new_pin);
        show_toast("PIN changed successfully");
        gtk_stack_set_visible_child_name(GTK_STACK(stack), "lock");
    }
    else
    {
        show_toast("Old PIN is incorrect");
    }
}

// ---------------- CSS ----------------
static void load_css(void)
{
    GtkCssProvider *provider = gtk_css_provider_new();

    gtk_css_provider_load_from_string(provider,
        "window { background: #0f172a; }"

        "label, entry, button {"
        "   font-family: 'Space Grotesk', sans-serif;"
        "}"

        ".card {"
        "   background: #131e36;"
        "   padding: 30px;"
        "   border-radius: 5px;"
        "}"

        "entry {"
        "   padding: 6px 10px;"
        "   border-radius: 2px;"
        "   border: none;"
        "}"

        "toast {"
        "   min-width: 300px;"
        "   border-radius: 5px;"
        "   height: 30px;"
        "   background: #3b82f6;"
        "}"

        "button {"
        "   background: #3b82f6;"
        "   color: white;"
        "   padding: 8px 10px;"
        "   border-radius: 2px;"
        "   border: none;"
        "}"

        "button:hover { background: #2563eb; }"

        "label { color: white; }"
    );

    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    g_object_unref(provider);
}

// ---------------- UI ----------------
static void activate(GtkApplication *app, gpointer user_data)
{
    load_css();

    // ---------------- WINDOW ----------------
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Password Manager");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    // ---------------- HEADER ----------------
    GtkWidget *header = gtk_header_bar_new();
    gtk_window_set_titlebar(GTK_WINDOW(window), header);

    GtkWidget *settings_btn = gtk_button_new_from_icon_name("emblem-system-symbolic");
    gtk_widget_set_tooltip_text(settings_btn, "Change PIN");
    g_signal_connect(settings_btn, "clicked", G_CALLBACK(open_settings), NULL);
    gtk_header_bar_pack_start(GTK_HEADER_BAR(header), settings_btn);

    // ---------------- STACK ----------------
    stack = gtk_stack_new();

    // ---------------- TOAST OVERLAY ----------------
    toast_overlay = ADW_TOAST_OVERLAY(adw_toast_overlay_new());
    adw_toast_overlay_set_child(toast_overlay, stack);

    gtk_window_set_child(GTK_WINDOW(window), GTK_WIDGET(toast_overlay));

    // ======================================================
    // 🔐 LOCK PAGE
    // ======================================================
    GtkWidget *lock_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(lock_container, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(lock_container, GTK_ALIGN_CENTER);

    GtkWidget *lock_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(lock_card, "card");
    gtk_widget_set_size_request(lock_card, 350, -1);

    GtkWidget *title = gtk_label_new("🔐 Unlock your Vault");

    pin_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(pin_entry), "PIN");
    gtk_entry_set_visibility(GTK_ENTRY(pin_entry), FALSE);

    GtkWidget *unlock_btn = gtk_button_new_with_label("Unlock");
    g_signal_connect(unlock_btn, "clicked", G_CALLBACK(open_main), NULL);

    gtk_box_append(GTK_BOX(lock_card), title);
    gtk_box_append(GTK_BOX(lock_card), pin_entry);
    gtk_box_append(GTK_BOX(lock_card), unlock_btn);

    gtk_box_append(GTK_BOX(lock_container), lock_card);

    gtk_stack_add_titled(GTK_STACK(stack), lock_container, "lock", "Lock");

    // ======================================================
    // 📦 MAIN PAGE
    // ======================================================
    GtkWidget *main_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(main_container, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(main_container, GTK_ALIGN_CENTER);

    GtkWidget *main_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(main_card, "card");

    GtkWidget *main_label = gtk_label_new("🔑 Saved Credentials");

    GtkWidget *back_btn = gtk_button_new_with_label("⬅ Back");
    g_signal_connect(back_btn, "clicked", G_CALLBACK(go_lock), NULL);

    gtk_box_append(GTK_BOX(main_card), main_label);
    gtk_box_append(GTK_BOX(main_card), back_btn);

    gtk_box_append(GTK_BOX(main_container), main_card);

    gtk_stack_add_titled(GTK_STACK(stack), main_container, "main", "Main");

    // ======================================================
    // ⚙ SETTINGS PAGE
    // ======================================================
    GtkWidget *settings_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(settings_container, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(settings_container, GTK_ALIGN_CENTER);

    GtkWidget *settings_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(settings_card, "card");
    gtk_widget_set_size_request(settings_card, 350, -1);

    GtkWidget *settings_title = gtk_label_new("⚙ Change PIN");

    old_pin_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(old_pin_entry), "Old PIN");
    gtk_entry_set_visibility(GTK_ENTRY(old_pin_entry), FALSE);

    new_pin_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(new_pin_entry), "New PIN");
    gtk_entry_set_visibility(GTK_ENTRY(new_pin_entry), FALSE);

    GtkWidget *change_btn = gtk_button_new_with_label("Update PIN");
    g_signal_connect(change_btn, "clicked", G_CALLBACK(change_pin), NULL);

    GtkWidget *settings_back_btn = gtk_button_new_with_label("⬅ Back");
    g_signal_connect(settings_back_btn, "clicked", G_CALLBACK(go_lock), NULL);

    gtk_box_append(GTK_BOX(settings_card), settings_title);
    gtk_box_append(GTK_BOX(settings_card), old_pin_entry);
    gtk_box_append(GTK_BOX(settings_card), new_pin_entry);
    gtk_box_append(GTK_BOX(settings_card), change_btn);
    gtk_box_append(GTK_BOX(settings_card), settings_back_btn);

    gtk_box_append(GTK_BOX(settings_container), settings_card);

    gtk_stack_add_titled(GTK_STACK(stack), settings_container, "settings", "Settings");

    // ---------------- START ----------------
    gtk_stack_set_visible_child_name(GTK_STACK(stack), "lock");

    gtk_window_present(GTK_WINDOW(window));
}

// ---------------- MAIN ----------------
int main(int argc, char **argv)
{
    g_autoptr(AdwApplication) app = adw_application_new(
        "org.gtk.passwordmanager",
        G_APPLICATION_DEFAULT_FLAGS
    );

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    return g_application_run(G_APPLICATION(app), argc, argv);
}