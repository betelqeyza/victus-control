#include "fan.hpp"
#include <iostream>

VictusFanControl::VictusFanControl(std::shared_ptr<VictusSocketClient> client) : socket_client(client)
{
	fan_page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
	gtk_widget_set_margin_top(fan_page, 20);
	gtk_widget_set_margin_bottom(fan_page, 20);
	gtk_widget_set_margin_start(fan_page, 20);
	gtk_widget_set_margin_end(fan_page, 20);

	update_current_state();

	toggle_button = gtk_button_new_with_label(current_state == "AUTO" ? "Set Fan: AUTO" : "Set Fan: MAX");
	gtk_box_append(GTK_BOX(fan_page), toggle_button);
	g_signal_connect(toggle_button, "clicked", G_CALLBACK(on_toggle_clicked), this);

	apply_button = gtk_button_new_with_label("Apply");
	gtk_box_append(GTK_BOX(fan_page), apply_button);
	g_signal_connect(apply_button, "clicked", G_CALLBACK(on_apply_clicked), this);

	state_label = gtk_label_new(("Current State: " + current_state).c_str());
	gtk_widget_set_halign(state_label, GTK_ALIGN_START);
	gtk_box_append(GTK_BOX(fan_page), state_label);

	fan1_speed_label = gtk_label_new("Fan1 Speed: N/A RPM");
	gtk_widget_set_halign(fan1_speed_label, GTK_ALIGN_START);
	gtk_box_append(GTK_BOX(fan_page), fan1_speed_label);

	fan2_speed_label = gtk_label_new("Fan2 Speed: N/A RPM");
	gtk_widget_set_halign(fan2_speed_label, GTK_ALIGN_START);
	gtk_box_append(GTK_BOX(fan_page), fan2_speed_label);

	// === Always max button for HP Victus 16-s0xxx series ==========================================
	perma_button = gtk_button_new_with_label("Force MAX (∞)");
	gtk_box_append(GTK_BOX(fan_page), perma_button);

	g_signal_connect(perma_button, "clicked",G_CALLBACK(on_perma_clicked), this);


	update_state_label();
	update_fan_speeds();

	g_timeout_add_seconds(2, [](gpointer data) -> gboolean {
		VictusFanControl *self = static_cast<VictusFanControl *>(data);
		self->update_fan_speeds();
		return TRUE;
	}, this);
}

GtkWidget *VictusFanControl::get_page()
{
	return fan_page;
}

void VictusFanControl::update_current_state()
{
	auto response = socket_client->send_command_async(GET_FAN);
	std::string fan_state = response.get();

	if (fan_state == "AUTO" || fan_state == "MAX")
	{
		current_state = fan_state;
		automatic_mode = (fan_state == "AUTO");
	}
	else
	{
		std::cerr << "Error while getting fan information!" << fan_state << std::endl;
		current_state = "AUTO";
		automatic_mode = true;
	}
}

void VictusFanControl::update_fan_mode(bool automatic)
{
	automatic_mode = automatic;
	gtk_button_set_label(GTK_BUTTON(toggle_button), automatic ? "Set Fan: AUTO" : "Set Fan: MAX");
}

void VictusFanControl::update_fan_speeds()
{
	auto response1 = socket_client->send_command_async(GET_FAN_SPEED);
	std::string fan1_speed = response1.get();

	auto response2 = socket_client->send_command_async(GET_FAN_SPEED2);
	std::string fan2_speed = response2.get();

	std::string fan1_text = "Fan1 Speed: " + fan1_speed + " RPM";
	std::string fan2_text = "Fan2 Speed: " + fan2_speed + " RPM";

	gtk_label_set_text(GTK_LABEL(fan1_speed_label), fan1_text.c_str());
	gtk_label_set_text(GTK_LABEL(fan2_speed_label), fan2_text.c_str());
}


void VictusFanControl::update_state_label()
{
	std::string text = "Current State: " + current_state;

	gtk_label_set_text(GTK_LABEL(state_label), text.c_str());
}

void VictusFanControl::send_fan_command(const std::string& cmd)
{
    auto future = socket_client->send_command_async(SET_FAN, cmd);
    std::string reply = future.get();          
    if (reply != "OK")
        std::cerr << "EC error: " << reply << '\n';

    current_state = cmd;                       // Update UI 
    automatic_mode = (cmd == "AUTO");
    update_state_label();
    update_fan_mode(automatic_mode);
}

void VictusFanControl::on_toggle_clicked(GtkWidget *widget, gpointer data)
{
	VictusFanControl *self = static_cast<VictusFanControl *>(data);

	self->update_fan_mode(!self->automatic_mode);
}

void VictusFanControl::on_apply_clicked(GtkWidget *, gpointer data)
{
    auto self = static_cast<VictusFanControl *>(data);

    // Firstly close if permax is enabled
    if (self->perma_timeout_id) {
        g_source_remove(self->perma_timeout_id);
        self->perma_timeout_id = 0;
        gtk_button_set_label(GTK_BUTTON(self->perma_button),
                             "Force MAX (∞)");
    }

    self->current_mode = self->automatic_mode ?
                         FanMode::AUTO : FanMode::ONE_SHOT_MAX;

    self->send_fan_command(self->automatic_mode ? "AUTO" : "MAX");
}

void VictusFanControl::on_perma_clicked(GtkWidget *, gpointer data)
{
    auto self = static_cast<VictusFanControl *>(data);

    if (self->current_mode == FanMode::PERMA_MAX)
    {
        // --- Quit permax 
        if (self->perma_timeout_id)
            g_source_remove(self->perma_timeout_id);

        self->perma_timeout_id = 0;
        self->current_mode     = FanMode::AUTO;

        self->send_fan_command("AUTO");

        gtk_button_set_label(GTK_BUTTON(self->perma_button),
                             "Force MAX (∞)");
    }
    else
    {
        // Enable permax
        self->send_fan_command("MAX");

        self->perma_timeout_id = g_timeout_add_seconds(
            60,  // EC watchdog <~ 120 s
            [](gpointer d) -> gboolean {
                auto s = static_cast<VictusFanControl *>(d);
                s->send_fan_command("MAX");    // reset tiemr
                return G_SOURCE_CONTINUE;
            },
            self);

        self->current_mode = FanMode::PERMA_MAX;

        gtk_button_set_label(GTK_BUTTON(self->perma_button),
                             "Stop PERMA MAX");
    }
}

VictusFanControl::~VictusFanControl()
{
    if (perma_timeout_id)
        g_source_remove(perma_timeout_id);
}