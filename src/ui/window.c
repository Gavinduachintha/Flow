#include "ui/window.h"

#include <gtk/gtk.h>
#include <math.h>

#include "fan.h"
#include "system_info.h"
#include "thermal.h"

#define AUTO_TEMP_MIN 45.0
#define AUTO_TEMP_MAX 75.0
#define TEMP_WARM 60.0
#define PWM_MAX 255
#define REFRESH_SECONDS 2
#define DEVELOPER_GITHUB "https://github.com/Gavinduachintha"
#define PROJECT_GITHUB "https://github.com/Gavinduachintha/Flow"

typedef struct {
    GtkWidget *window;
    GtkWidget *temperature_value;
    GtkWidget *temperature_bar;
    GtkWidget *temperature_chip;
    GtkWidget *fan_value;
    GtkWidget *frequency_value;
    GtkWidget *status_label;
    GtkWidget *auto_switch;
    GtkWidget *pwm_scale;
    GtkWidget *pwm_value_label;
    guint timer_id;
    gboolean auto_mode;
    gboolean updating_scale;
    gboolean startup_refresh;
    int pwm_value;
} FlowUI;

/* ---------- styling ---------- */

static void
apply_css (void)
{
    GtkCssProvider *provider;
    GdkDisplay *display;
    GtkSettings *settings;

    const char *css =
        /* ============================================================
         * Flow – CLI-matching dark orange theme
         * ============================================================ */
        "window.flow-window {"
        "  background: #0c0c0c;"
        "  color: #f5f5f5;"
        "  font-family: 'Manrope', 'Cantarell', sans-serif;"
        "}\n"
        "scrolledwindow, scrolledwindow viewport { background: transparent; }\n"

        /* ---------- Header ---------- */
        "headerbar.flow-header {"
        "  background: #0c0c0c;"
        "  box-shadow: none;"
        "  border-bottom: 1px solid #222222;"
        "  min-height: 48px;"
        "  padding: 0 8px;"
        "}\n"
        ".app-title {"
        "  font-size: 15px;"
        "  font-weight: 800;"
        "  color: #ffffff;"
        "  letter-spacing: 0.3px;"
        "}\n"
        ".app-subtitle {"
        "  font-size: 11px;"
        "  color: #888888;"
        "}\n"
        "headerbar.flow-header button.flat {"
        "  color: #888888;"
        "  border-radius: 8px;"
        "}\n"
        "headerbar.flow-header button.flat:hover {"
        "  background: #1a1a1a;"
        "  color: #ffaf00;"
        "}\n"

        /* ---------- Hero (temperature) ---------- */
        ".hero {"
        "  background: #141414;"
        "  border-radius: 16px;"
        "  padding: 18px 20px;"
        "  border: 1px solid #222222;"
        "}\n"
        ".hero-label {"
        "  color: #888888;"
        "  font-size: 12px;"
        "  font-weight: 600;"
        "  letter-spacing: 0.4px;"
        "  text-transform: uppercase;"
        "}\n"
        ".hero-value {"
        "  font-size: 56px;"
        "  font-weight: 800;"
        "  letter-spacing: -1.5px;"
        "  color: #ffaf00;"
        "}\n"
        ".hero-value.temp-warm { color: #ff9f1a; }\n"
        ".hero-value.temp-hot  { color: #ff5c5c; }\n"
        ".hero-note {"
        "  color: #666666;"
        "  font-size: 11px;"
        "}\n"

        /* State chip */
        ".chip {"
        "  border-radius: 999px;"
        "  padding: 3px 10px;"
        "  font-size: 11px;"
        "  font-weight: 700;"
        "  background: rgba(255,175,0,0.12);"
        "  color: #ffaf00;"
        "}\n"
        ".chip.temp-warm {"
        "  background: rgba(255,159,26,0.14);"
        "  color: #ff9f1a;"
        "}\n"
        ".chip.temp-hot {"
        "  background: rgba(255,92,92,0.15);"
        "  color: #ff5c5c;"
        "}\n"

        /* Thermal bar */
        "levelbar.thermal trough {"
        "  background: #0c0c0c;"
        "  border-radius: 999px;"
        "  min-height: 8px;"
        "  padding: 0;"
        "}\n"
        "levelbar.thermal block.filled {"
        "  border-radius: 999px;"
        "  min-height: 8px;"
        "}\n"
        "levelbar.thermal block.empty { background: transparent; }\n"
        "levelbar.thermal block.temp-ok   { background: #ffaf00; }\n"
        "levelbar.thermal block.temp-warm { background: #ff9f1a; }\n"
        "levelbar.thermal block.temp-hot  { background: #ff5c5c; }\n"

        /* ---------- Stat tiles ---------- */
        ".tile {"
        "  background: #141414;"
        "  border-radius: 14px;"
        "  padding: 14px 16px;"
        "  border: 1px solid #222222;"
        "}\n"
        ".tile-icon {"
        "  background: #1c1c1c;"
        "  color: #ffaf00;"
        "  border-radius: 10px;"
        "  padding: 7px;"
        "}\n"
        ".tile-label {"
        "  color: #888888;"
        "  font-size: 11px;"
        "  font-weight: 600;"
        "  letter-spacing: 0.3px;"
        "}\n"
        ".tile-value {"
        "  color: #ffffff;"
        "  font-size: 22px;"
        "  font-weight: 800;"
        "}\n"

        /* ---------- Control panel ---------- */
        ".panel {"
        "  background: #141414;"
        "  border-radius: 16px;"
        "  padding: 16px 18px;"
        "  border: 1px solid #222222;"
        "}\n"
        ".panel-title {"
        "  color: #ffffff;"
        "  font-size: 14px;"
        "  font-weight: 700;"
        "}\n"
        ".panel-hint {"
        "  color: #777777;"
        "  font-size: 11.5px;"
        "}\n"
        ".pwm-value {"
        "  color: #ffffff;"
        "  font-size: 12.5px;"
        "  font-weight: 700;"
        "}\n"

        /* Switch – orange when active */
        "switch {"
        "  background: #222222;"
        "  border-radius: 999px;"
        "  border: none;"
        "  min-width: 42px;"
        "  min-height: 24px;"
        "}\n"
        "switch:checked { background: #ffaf00; }\n"
        "switch slider {"
        "  background: #ffffff;"
        "  border-radius: 999px;"
        "  min-width: 20px;"
        "  min-height: 20px;"
        "}\n"

        /* Scale / slider */
        "scale trough {"
        "  background: #0c0c0c;"
        "  border-radius: 999px;"
        "  min-height: 6px;"
        "}\n"
        "scale highlight {"
        "  background: #ffaf00;"
        "  border-radius: 999px;"
        "}\n"
        "scale slider {"
        "  background: #ffffff;"
        "  border-radius: 999px;"
        "  min-width: 18px;"
        "  min-height: 18px;"
        "  box-shadow: 0 0 0 3px rgba(255,175,0,0.25);"
        "}\n"
        "scale:disabled { opacity: 0.4; }\n"

        /* Status pill */
        ".status-pill {"
        "  border-radius: 999px;"
        "  padding: 5px 12px;"
        "  font-size: 11.5px;"
        "  font-weight: 700;"
        "  background: rgba(255,175,0,0.10);"
        "  color: #ffaf00;"
        "}\n"
        ".status-error {"
        "  background: rgba(255,92,92,0.12);"
        "  color: #ff5c5c;"
        "}\n";

    settings = gtk_settings_get_default ();
    if (settings != NULL) {
        g_object_set (settings, "gtk-application-prefer-dark-theme", TRUE, NULL);
    }

    provider = gtk_css_provider_new ();
#if GTK_CHECK_VERSION(4, 12, 0)
    gtk_css_provider_load_from_string (provider, css);
#else
    gtk_css_provider_load_from_data (provider, css, -1);
#endif

    display = gdk_display_get_default ();
    if (display != NULL) {
        gtk_style_context_add_provider_for_display (
            display,
            GTK_STYLE_PROVIDER (provider),
            GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    g_object_unref (provider);
}

/* ---------- widget helpers ---------- */

static GtkWidget *
make_stat_tile (const char  *icon_name,
                const char  *title,
                GtkWidget  **value_label)
{
    GtkWidget *tile;
    GtkWidget *icon;
    GtkWidget *label;

    tile = gtk_box_new (GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class (tile, "tile");
    gtk_widget_set_hexpand (tile, TRUE);

    icon = gtk_image_new_from_icon_name (icon_name);
    gtk_image_set_pixel_size (GTK_IMAGE (icon), 18);
    gtk_widget_add_css_class (icon, "tile-icon");
    gtk_widget_set_halign (icon, GTK_ALIGN_START);

    label = gtk_label_new (title);
    gtk_widget_set_halign (label, GTK_ALIGN_START);
    gtk_widget_add_css_class (label, "tile-label");

    *value_label = gtk_label_new ("--");
    gtk_widget_set_halign (*value_label, GTK_ALIGN_START);
    gtk_widget_add_css_class (*value_label, "tile-value");

    gtk_box_append (GTK_BOX (tile), icon);
    gtk_box_append (GTK_BOX (tile), label);
    gtk_box_append (GTK_BOX (tile), *value_label);

    return tile;
}

static void
set_heat_class (GtkWidget  *widget,
                double      temperature)
{
    gtk_widget_remove_css_class (widget, "temp-warm");
    gtk_widget_remove_css_class (widget, "temp-hot");

    if (temperature >= AUTO_TEMP_MAX) {
        gtk_widget_add_css_class (widget, "temp-hot");
    } else if (temperature >= TEMP_WARM) {
        gtk_widget_add_css_class (widget, "temp-warm");
    }
}

static void
set_status_error (FlowUI *ui,
                  const char *message)
{
    gtk_label_set_text (GTK_LABEL (ui->status_label), message);
    gtk_widget_add_css_class (ui->status_label, "status-error");
}

static void
set_status_ok (FlowUI *ui)
{
    gtk_label_set_text (GTK_LABEL (ui->status_label), "Fan control ready");
    gtk_widget_remove_css_class (ui->status_label, "status-error");
}

/* ---------- fan logic ---------- */

static void
write_fan_pwm (FlowUI *ui,
               int         pwm)
{
    if (set_fan_speed (pwm) != 0) {
        set_status_error (
            ui,
            "Fan write failed - check PWM permissions");
        return;
    }

    ui->pwm_value = pwm;
    set_status_ok (ui);
}

static int
temperature_to_pwm (double temperature)
{
    double range;
    int pwm;

    if (temperature <= AUTO_TEMP_MIN) {
        return 0;
    }
    if (temperature >= AUTO_TEMP_MAX) {
        return PWM_MAX;
    }

    range = AUTO_TEMP_MAX - AUTO_TEMP_MIN;
    pwm = (int) lround (
        ((temperature - AUTO_TEMP_MIN) / range) * (double) PWM_MAX);

    return pwm;
}

static void
update_pwm_controls (FlowUI *ui,
                     int         pwm)
{
    int percentage;
    char text[32];

    percentage = (int) lround (((double) pwm / (double) PWM_MAX) * 100.0);

    ui->updating_scale = TRUE;
    gtk_range_set_value (GTK_RANGE (ui->pwm_scale), (double) pwm);
    ui->updating_scale = FALSE;

    g_snprintf (text, sizeof (text), "%d PWM  (%d%%)", pwm, percentage);
    gtk_label_set_text (GTK_LABEL (ui->pwm_value_label), text);
}

static gboolean
refresh_readings (gpointer user_data)
{
    FlowUI *ui;
    double temperature;
    double frequency;
    int fan_rpm;
    char text[64];

    ui = (FlowUI *) user_data;

    if (get_cpu_temperature (&temperature) == 0) {
        const char *state;

        g_snprintf (text, sizeof (text), "%.1f °C", temperature);
        gtk_label_set_text (GTK_LABEL (ui->temperature_value), text);

        if (temperature >= AUTO_TEMP_MAX) {
            state = "Hot";
        } else if (temperature >= TEMP_WARM) {
            state = "Warm";
        } else {
            state = "Cool";
        }
        gtk_label_set_text (GTK_LABEL (ui->temperature_chip), state);
        set_heat_class (ui->temperature_value, temperature);
        set_heat_class (ui->temperature_chip, temperature);

        if (temperature < 0.0) {
            temperature = 0.0;
        } else if (temperature > 100.0) {
            temperature = 100.0;
        }
        gtk_level_bar_set_value (
            GTK_LEVEL_BAR (ui->temperature_bar),
            temperature);

        if (ui->auto_mode && ui->startup_refresh) {
            update_pwm_controls (ui, temperature_to_pwm (temperature));
            ui->pwm_value = temperature_to_pwm (temperature);
            ui->startup_refresh = FALSE;
        } else if (ui->auto_mode) {
            int pwm = temperature_to_pwm (temperature);
            update_pwm_controls (ui, pwm);
            ui->pwm_value = pwm;
        }
    } else {
        gtk_label_set_text (
            GTK_LABEL (ui->temperature_value),
            "-- °C");
        gtk_label_set_text (GTK_LABEL (ui->temperature_chip), "No data");
    }

    if (get_fan_speed (&fan_rpm) == 0) {
        g_snprintf (text, sizeof (text), "%d RPM", fan_rpm);
        gtk_label_set_text (GTK_LABEL (ui->fan_value), text);
    } else {
        gtk_label_set_text (GTK_LABEL (ui->fan_value), "-- RPM");
    }

    if (get_cpu_frequency (&frequency) == 0) {
        g_snprintf (text, sizeof (text), "%.2f GHz", frequency);
        gtk_label_set_text (GTK_LABEL (ui->frequency_value), text);
    } else {
        gtk_label_set_text (GTK_LABEL (ui->frequency_value), "-- GHz");
    }

    return G_SOURCE_CONTINUE;
}

/* ---------- callbacks ---------- */

static void
on_pwm_changed (GtkRange    *range,
                gpointer     user_data)
{
    FlowUI *ui;
    int pwm;

    ui = (FlowUI *) user_data;
    if (ui->updating_scale) {
        return;
    }

    pwm = (int) lround (gtk_range_get_value (range));
    update_pwm_controls (ui, pwm);

    if (!ui->auto_mode) {
        write_fan_pwm (ui, pwm);
    }
}

static gboolean
on_auto_mode_changed (GtkSwitch *sw,
                      gboolean   state,
                      gpointer   user_data)
{
    FlowUI *ui;

    (void) sw;

    ui = (FlowUI *) user_data;

    if (state) {
        if (set_pwm_enable (2) != 0) {
            set_status_error (
                ui,
                "Fan mode failed - check PWM permissions");
            return TRUE;
        }
        ui->auto_mode = TRUE;
        ui->startup_refresh = FALSE;
        gtk_widget_set_sensitive (ui->pwm_scale, FALSE);
        gtk_label_set_text (
            GTK_LABEL (ui->status_label),
            "Automatic fan control");
        gtk_widget_remove_css_class (ui->status_label, "status-error");
    } else {
        if (set_pwm_enable (1) != 0) {
            set_status_error (
                ui,
                "Fan mode failed - check PWM permissions");
            return TRUE;
        }
        ui->auto_mode = FALSE;
        gtk_widget_set_sensitive (ui->pwm_scale, TRUE);
        write_fan_pwm (ui, ui->pwm_value >= 0 ? ui->pwm_value : 128);
        gtk_label_set_text (
            GTK_LABEL (ui->status_label),
            "Manual fan control");
        gtk_widget_remove_css_class (ui->status_label, "status-error");
    }

    return FALSE;
}

static void
on_window_destroy (GtkWidget *window,
                   gpointer   user_data)
{
    FlowUI *ui;

    (void) window;

    ui = (FlowUI *) user_data;
    if (ui->timer_id != 0) {
        g_source_remove (ui->timer_id);
        ui->timer_id = 0;
    }
    g_free (ui);
}

static void
on_about_clicked (GtkButton *button,
                  gpointer   user_data)
{
    GtkWidget *about;
    const char *authors[] = {"Gavinduachintha", NULL};

    (void) button;

    about = gtk_about_dialog_new ();
    gtk_about_dialog_set_program_name (
        GTK_ABOUT_DIALOG (about),
        "Flow");
    gtk_about_dialog_set_logo_icon_name (
        GTK_ABOUT_DIALOG (about),
        "flow");
    gtk_about_dialog_set_version (
        GTK_ABOUT_DIALOG (about),
        "1.0");
    gtk_about_dialog_set_comments (
        GTK_ABOUT_DIALOG (about),
        "Raspberry Pi 5 fan and system monitor.\n"
        "Developer: " DEVELOPER_GITHUB);
    gtk_about_dialog_set_authors (
        GTK_ABOUT_DIALOG (about),
        (const char **) authors);
    gtk_about_dialog_set_copyright (
        GTK_ABOUT_DIALOG (about),
        "Copyright © 2026 Gavinduachintha");
    gtk_about_dialog_set_website (
        GTK_ABOUT_DIALOG (about),
        PROJECT_GITHUB);
    gtk_about_dialog_set_website_label (
        GTK_ABOUT_DIALOG (about),
        "View project on GitHub");

    gtk_window_set_transient_for (
        GTK_WINDOW (about),
        GTK_WINDOW (user_data));
    gtk_window_set_modal (GTK_WINDOW (about), TRUE);
    gtk_window_present (GTK_WINDOW (about));
}

/* ---------- window ---------- */

static GtkWidget *
build_header (GtkWidget *window)
{
    GtkWidget *header_bar;
    GtkWidget *title_box;
    GtkWidget *title;
    GtkWidget *subtitle;
    GtkWidget *about_button;

    header_bar = gtk_header_bar_new ();
    gtk_widget_add_css_class (header_bar, "flow-header");
    gtk_header_bar_set_show_title_buttons (GTK_HEADER_BAR (header_bar), TRUE);

    title_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
    title = gtk_label_new ("Flow");
    gtk_widget_add_css_class (title, "app-title");
    subtitle = gtk_label_new ("Raspberry Pi 5");
    gtk_widget_add_css_class (subtitle, "app-subtitle");
    gtk_box_append (GTK_BOX (title_box), title);
    gtk_box_append (GTK_BOX (title_box), subtitle);
    gtk_header_bar_set_title_widget (GTK_HEADER_BAR (header_bar), title_box);

    about_button = gtk_button_new_from_icon_name ("help-about-symbolic");
    gtk_widget_add_css_class (about_button, "flat");
    gtk_widget_set_tooltip_text (about_button, "About Flow");
    g_signal_connect (
        about_button,
        "clicked",
        G_CALLBACK (on_about_clicked),
        window);
    gtk_header_bar_pack_end (GTK_HEADER_BAR (header_bar), about_button);

    return header_bar;
}

static GtkWidget *
build_hero (FlowUI *ui)
{
    GtkWidget *hero;
    GtkWidget *top_row;
    GtkWidget *label;
    GtkWidget *note;
    char note_text[96];

    hero = gtk_box_new (GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_add_css_class (hero, "hero");

    top_row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 8);
    label = gtk_label_new ("CPU temperature");
    gtk_widget_add_css_class (label, "hero-label");
    gtk_widget_set_hexpand (label, TRUE);
    gtk_widget_set_halign (label, GTK_ALIGN_START);

    ui->temperature_chip = gtk_label_new ("Cool");
    gtk_widget_add_css_class (ui->temperature_chip, "chip");
    gtk_box_append (GTK_BOX (top_row), label);
    gtk_box_append (GTK_BOX (top_row), ui->temperature_chip);

    ui->temperature_value = gtk_label_new ("-- °C");
    gtk_widget_set_halign (ui->temperature_value, GTK_ALIGN_START);
    gtk_widget_add_css_class (ui->temperature_value, "hero-value");

    ui->temperature_bar = gtk_level_bar_new ();
    gtk_widget_add_css_class (ui->temperature_bar, "thermal");
    gtk_level_bar_set_min_value (GTK_LEVEL_BAR (ui->temperature_bar), 0.0);
    gtk_level_bar_set_max_value (GTK_LEVEL_BAR (ui->temperature_bar), 100.0);
    gtk_level_bar_remove_offset_value (GTK_LEVEL_BAR (ui->temperature_bar), "low");
    gtk_level_bar_remove_offset_value (GTK_LEVEL_BAR (ui->temperature_bar), "high");
    gtk_level_bar_remove_offset_value (GTK_LEVEL_BAR (ui->temperature_bar), "full");
    gtk_level_bar_add_offset_value (
        GTK_LEVEL_BAR (ui->temperature_bar), "temp-ok", TEMP_WARM);
    gtk_level_bar_add_offset_value (
        GTK_LEVEL_BAR (ui->temperature_bar), "temp-warm", AUTO_TEMP_MAX);
    gtk_level_bar_add_offset_value (
        GTK_LEVEL_BAR (ui->temperature_bar), "temp-hot", 100.0);
    gtk_level_bar_set_value (GTK_LEVEL_BAR (ui->temperature_bar), 0.0);
    gtk_widget_set_margin_top (ui->temperature_bar, 8);

    g_snprintf (note_text, sizeof (note_text),
                "Fan starts at %.0f °C and reaches full speed at %.0f °C",
                AUTO_TEMP_MIN, AUTO_TEMP_MAX);
    note = gtk_label_new (note_text);
    gtk_widget_set_halign (note, GTK_ALIGN_START);
    gtk_widget_set_margin_top (note, 4);
    gtk_widget_add_css_class (note, "hero-note");

    gtk_box_append (GTK_BOX (hero), top_row);
    gtk_box_append (GTK_BOX (hero), ui->temperature_value);
    gtk_box_append (GTK_BOX (hero), ui->temperature_bar);
    gtk_box_append (GTK_BOX (hero), note);

    return hero;
}

static GtkWidget *
build_control_panel (FlowUI *ui)
{
    GtkWidget *panel;
    GtkWidget *header_row;
    GtkWidget *text_col;
    GtkWidget *title;
    GtkWidget *hint;

    panel = gtk_box_new (GTK_ORIENTATION_VERTICAL, 14);
    gtk_widget_add_css_class (panel, "panel");

    header_row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 12);
    text_col = gtk_box_new (GTK_ORIENTATION_VERTICAL, 2);
    gtk_widget_set_hexpand (text_col, TRUE);

    title = gtk_label_new ("Automatic mode");
    gtk_widget_set_halign (title, GTK_ALIGN_START);
    gtk_widget_add_css_class (title, "panel-title");

    hint = gtk_label_new ("Let the system match fan speed to temperature");
    gtk_widget_set_halign (hint, GTK_ALIGN_START);
    gtk_label_set_wrap (GTK_LABEL (hint), TRUE);
    gtk_label_set_xalign (GTK_LABEL (hint), 0.0f);
    gtk_widget_add_css_class (hint, "panel-hint");

    gtk_box_append (GTK_BOX (text_col), title);
    gtk_box_append (GTK_BOX (text_col), hint);

    ui->auto_switch = gtk_switch_new ();
    gtk_switch_set_active (GTK_SWITCH (ui->auto_switch), TRUE);
    gtk_widget_set_valign (ui->auto_switch, GTK_ALIGN_CENTER);

    gtk_box_append (GTK_BOX (header_row), text_col);
    gtk_box_append (GTK_BOX (header_row), ui->auto_switch);

    ui->pwm_scale = gtk_scale_new_with_range (
        GTK_ORIENTATION_HORIZONTAL,
        0.0,
        (double) PWM_MAX,
        1.0);
    gtk_scale_set_draw_value (GTK_SCALE (ui->pwm_scale), FALSE);
    gtk_widget_set_sensitive (ui->pwm_scale, FALSE);
    gtk_range_set_value (GTK_RANGE (ui->pwm_scale), 128.0);

    ui->pwm_value_label = gtk_label_new ("128 PWM  (50%)");
    gtk_widget_set_halign (ui->pwm_value_label, GTK_ALIGN_END);
    gtk_widget_add_css_class (ui->pwm_value_label, "pwm-value");

    ui->status_label = gtk_label_new ("Automatic fan control");
    gtk_widget_set_halign (ui->status_label, GTK_ALIGN_START);
    gtk_widget_add_css_class (ui->status_label, "status-pill");
    gtk_widget_set_margin_top (ui->status_label, 4);

    gtk_box_append (GTK_BOX (panel), header_row);
    gtk_box_append (GTK_BOX (panel), ui->pwm_scale);
    gtk_box_append (GTK_BOX (panel), ui->pwm_value_label);
    gtk_box_append (GTK_BOX (panel), ui->status_label);

    return panel;
}

GtkWidget *
flow_window_new (GtkApplication *app)
{
    FlowUI *ui;
    GtkWidget *window;
    GtkWidget *scroller;
    GtkWidget *main_box;
    GtkWidget *stats_row;
    GtkWidget *fan_tile;
    GtkWidget *frequency_tile;

    ui = g_new0 (FlowUI, 1);
    ui->auto_mode = TRUE;
    ui->startup_refresh = TRUE;
    ui->pwm_value = -1;

    apply_css ();

    window = gtk_application_window_new (app);
    ui->window = window;
    gtk_widget_add_css_class (window, "flow-window");
    gtk_window_set_title (GTK_WINDOW (window), "Flow");
    gtk_window_set_icon_name (GTK_WINDOW (window), "flow");
    gtk_window_set_default_size (GTK_WINDOW (window), 400, 660);
    gtk_window_set_titlebar (GTK_WINDOW (window), build_header (window));

    scroller = gtk_scrolled_window_new ();
    gtk_scrolled_window_set_policy (
        GTK_SCROLLED_WINDOW (scroller),
        GTK_POLICY_NEVER,
        GTK_POLICY_AUTOMATIC);

    main_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top (main_box, 12);
    gtk_widget_set_margin_bottom (main_box, 12);
    gtk_widget_set_margin_start (main_box, 14);
    gtk_widget_set_margin_end (main_box, 14);
    gtk_scrolled_window_set_child (
        GTK_SCROLLED_WINDOW (scroller),
        main_box);
    gtk_window_set_child (GTK_WINDOW (window), scroller);

    /* hero: temperature */
    gtk_box_append (GTK_BOX (main_box), build_hero (ui));

    /* side-by-side stat tiles */
    stats_row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_box_set_homogeneous (GTK_BOX (stats_row), TRUE);

    fan_tile = make_stat_tile (
        "applications-system-symbolic", "Fan speed", &ui->fan_value);
    frequency_tile = make_stat_tile (
        "cpu", "CPU frequency", &ui->frequency_value);
    gtk_label_set_text (GTK_LABEL (ui->fan_value), "-- RPM");
    gtk_label_set_text (GTK_LABEL (ui->frequency_value), "-- GHz");

    gtk_box_append (GTK_BOX (stats_row), fan_tile);
    gtk_box_append (GTK_BOX (stats_row), frequency_tile);
    gtk_box_append (GTK_BOX (main_box), stats_row);

    /* controls */
    gtk_box_append (GTK_BOX (main_box), build_control_panel (ui));

    if (set_pwm_enable (2) != 0) {
        set_status_error (
            ui,
            "Fan mode failed - check PWM permissions");
    }

    g_signal_connect (
        ui->pwm_scale,
        "value-changed",
        G_CALLBACK (on_pwm_changed),
        ui);
    g_signal_connect (
        ui->auto_switch,
        "state-set",
        G_CALLBACK (on_auto_mode_changed),
        ui);
    g_signal_connect (
        window,
        "destroy",
        G_CALLBACK (on_window_destroy),
        ui);

    ui->timer_id = g_timeout_add_seconds (
        REFRESH_SECONDS,
        refresh_readings,
        ui);

    return window;
}