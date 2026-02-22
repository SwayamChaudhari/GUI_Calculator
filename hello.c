
#include <gtk/gtk.h>
#include <stdlib.h>
#include <stdio.h>

GtkWidget *display;

double firstNumber = 0;
char currentOperator = 0;
gboolean waitingForSecondNumber = FALSE;

// ---------------- CSS STYLING ----------------
static void apply_css() {
    GtkCssProvider *provider = gtk_css_provider_new();

    const char *css =
        "label {"
        "  font-size: 30px;"
        "  font-weight: bold;"
        "}"
        "button {"
        "  font-size: 20px;"
        "  border-radius: 10px;"
        "}";

    gtk_css_provider_load_from_string(provider, css);

    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_USER
    );
}

// ---------------- DIGIT CALLBACK ----------------
static void on_digit_clicked(GtkButton *button, gpointer user_data) {
    const char *digit = gtk_button_get_label(button);
    const char *current = gtk_label_get_text(GTK_LABEL(display));

    char new_text[100];

    if (waitingForSecondNumber || g_strcmp0(current, "0") == 0) {
        snprintf(new_text, sizeof(new_text), "%s", digit);
        waitingForSecondNumber = FALSE;
    } else {
        snprintf(new_text, sizeof(new_text), "%s%s", current, digit);
    }

    gtk_label_set_text(GTK_LABEL(display), new_text);
}

// ---------------- OPERATOR CALLBACK ----------------
static void on_operator_clicked(GtkButton *button, gpointer user_data) {
    const char *text = gtk_label_get_text(GTK_LABEL(display));

    firstNumber = atof(text);
    currentOperator = gtk_button_get_label(button)[0];
    waitingForSecondNumber = TRUE;
}

// ---------------- EQUAL CALLBACK ----------------
static void on_equal_clicked(GtkButton *button, gpointer user_data) {
    const char *text = gtk_label_get_text(GTK_LABEL(display));
    double secondNumber = atof(text);
    double result = 0;

    switch (currentOperator) {
        case '+': result = firstNumber + secondNumber; break;
        case '-': result = firstNumber - secondNumber; break;
        case '*': result = firstNumber * secondNumber; break;
        case '/':
            if (secondNumber != 0)
                result = firstNumber / secondNumber;
            else {
                gtk_label_set_text(GTK_LABEL(display), "Error");
                return;
            }
            break;
        default:
            return;
    }

    char result_text[100];
    snprintf(result_text, sizeof(result_text), "%g", result);
    gtk_label_set_text(GTK_LABEL(display), result_text);

    waitingForSecondNumber = TRUE;
}

// ---------------- CLEAR CALLBACK ----------------
static void on_clear_clicked(GtkButton *button, gpointer user_data) {
    gtk_label_set_text(GTK_LABEL(display), "0");
    firstNumber = 0;
    currentOperator = 0;
    waitingForSecondNumber = FALSE;
}

// ---------------- UI BUILD ----------------
static void activate(GtkApplication *app, gpointer user_data) {

    apply_css();

    GtkWidget *window;
    GtkWidget *vbox;
    GtkWidget *row;
    GtkWidget *button;

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 280, 380);

    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_margin_top(vbox, 12);
    gtk_widget_set_margin_bottom(vbox, 12);
    gtk_widget_set_margin_start(vbox, 12);
    gtk_widget_set_margin_end(vbox, 12);

    gtk_window_set_child(GTK_WINDOW(window), vbox);

    // -------- DISPLAY --------
    display = gtk_label_new("0");
    gtk_widget_set_size_request(display, -1, 55);
    gtk_label_set_xalign(GTK_LABEL(display), 1.0);
    gtk_widget_set_margin_bottom(display, 8);

    gtk_box_append(GTK_BOX(vbox), display);

    // -------- BUTTON LAYOUT --------
    const char *layout[4][4] = {
        {"7","8","9","+"},
        {"4","5","6","-"},
        {"1","2","3","*"},
        {"C","0","=","/"}
    };

    for (int r = 0; r < 4; r++) {
        row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
        gtk_box_append(GTK_BOX(vbox), row);

        for (int c = 0; c < 4; c++) {

            button = gtk_button_new_with_label(layout[r][c]);

            gtk_widget_set_size_request(button, 55, 55);
            gtk_widget_set_hexpand(button, TRUE);

            char ch = layout[r][c][0];

            if (ch == '=')
                g_signal_connect(button, "clicked", G_CALLBACK(on_equal_clicked), NULL);
            else if (ch == 'C')
                g_signal_connect(button, "clicked", G_CALLBACK(on_clear_clicked), NULL);
            else if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
                g_signal_connect(button, "clicked", G_CALLBACK(on_operator_clicked), NULL);
            else
                g_signal_connect(button, "clicked", G_CALLBACK(on_digit_clicked), NULL);

            gtk_box_append(GTK_BOX(row), button);
        }
    }

    gtk_window_present(GTK_WINDOW(window));
}

// ---------------- MAIN ----------------
int main(int argc, char *argv[]) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("com.example.calculator", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}

