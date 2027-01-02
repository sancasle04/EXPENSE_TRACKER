import customtkinter as ctk
from dashboard import build_dashboard


# ==========================
# APPEARANCE
# ==========================

ctk.set_appearance_mode("light")
ctk.set_default_color_theme("green")


#15172B# ==========================
# MAIN WINDOW
# ==========================

app = ctk.CTk()

app.title("Expense Tracker")
app.geometry("1100x700")
app.minsize(900, 600)
app.configure(fg_color="#15172B")


# ==========================
# SIDEBAR
# ==========================

sidebar = ctk.CTkFrame(
    app,
    width=260,
    corner_radius=15,
    fg_color="#15172B",
    border_width=2,
    border_color="#6545C4"
)

sidebar.pack(
    side="left",
    fill="y",
    padx=10,
    pady=10
)

sidebar.pack_propagate(False)
#frames can adjust its requested size based on the widget inside it making it false - disabling this feature



# ==========================
# LOGO
# ==========================

logo = ctk.CTkLabel(
    sidebar,
    text="◈",
    font=("Arial", 55, "bold"),
    text_color="#986BFF"
)

logo.pack(pady=(30, 5))


# ==========================
# APPLICATION TITLE
# ==========================

title = ctk.CTkLabel(
    sidebar,
    text="EXPENSE\nTRACKER",
    font=("Arial", 25, "bold"),
    text_color="#986BFF"
)

title.pack(pady=(0, 40))


# ==========================
# NAVIGATION BUTTONS
# ==========================

dashboard_btn = ctk.CTkButton(
    sidebar,
    text="⌂   Dashboard",
    height=48,
    corner_radius=10,
    fg_color="#5836A8",
    hover_color="#704BC5",
    font=("Arial", 15, "bold"),
    anchor="e"
)

dashboard_btn.pack(
    fill="x",
    padx=20,
    pady=6
)


transactions_btn = ctk.CTkButton(
    sidebar,
    text="▤   Transactions",
    height=48,
    corner_radius=10,
    fg_color="transparent",
    hover_color="#292B48",
    font=("Arial", 15),
    anchor="w"
)

transactions_btn.pack(
    fill="x",
    padx=20,
    pady=6
)


statistics_btn = ctk.CTkButton(
    sidebar,
    text="▥   Statistics",
    height=48,
    corner_radius=10,
    fg_color="transparent",
    hover_color="#292B48",
    font=("Arial", 15),
    anchor="w"
)

statistics_btn.pack(
    fill="x",
    padx=20,
    pady=6
)


settings_btn = ctk.CTkButton(
    sidebar,
    text="⚙   Settings",
    height=48,
    corner_radius=10,
    fg_color="transparent",
    hover_color="#292B48",
    font=("Arial", 15),
    anchor="w"
)

settings_btn.pack(
    fill="x",
    padx=20,
    pady=6
)


# ==========================
# SIDEBAR FOOTER
# ==========================

footer_dev = ctk.CTkFrame(
    sidebar,
    fg_color="#15172B",
    corner_radius=12
)

footer_dev.pack(
    side="bottom",
    fill="x",
    padx=18,
    pady=10
)

footer_dev_text = ctk.CTkLabel(
    footer_dev,
    text="sancasle04",
    font=("Arial", 10),
    text_color="#C4B5FD"
)

footer_dev_text.pack(pady=15)


footer = ctk.CTkFrame(
    sidebar,
    fg_color="#20223D",
    corner_radius=12
)

footer.pack(
    side="bottom",
    fill="x",
    padx=18,
    pady=10
)

footer_text = ctk.CTkLabel(
    footer,
    text="Track. Plan. Save.",
    font=("Arial", 15),
    text_color="#C4B5FD"
)

footer_text.pack(pady=20)


# ==========================
# MAIN CONTENT
# ==========================

mainbar = ctk.CTkFrame(
    app,
    fg_color="#0D1020",
    corner_radius=0
)

mainbar.pack(
    side="right",
    fill="both",
    expand=True
)


# ==========================
# DASHBOARD
# ==========================

build_dashboard(mainbar)


# ==========================
# RUN APPLICATION
# ==========================

app.mainloop()
