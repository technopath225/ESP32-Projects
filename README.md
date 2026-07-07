# ESP32 Smart Wi-Fi Control Dashboard

A web-based ESP32 project that creates a Wi-Fi access point and hosts a responsive dashboard for controlling two GPIO outputs. Users can connect directly to the ESP32 through its wireless network and switch connected devices on or off using any web browser—no internet connection required.

HOW TO USE 
<img width="1920" height="1080" alt="Image" src="https://github.com/user-attachments/assets/6f4a5080-67df-40a8-9b19-95d7f99603d9" />

### Features

* ESP32 operates as a Wi-Fi Access Point (AP)
* Built-in HTTP web server
* Modern, responsive web interface
* Control of two GPIO outputs independently
* Real-time ON/OFF status display
* Works from any smartphone, tablet, or computer with a web browser

### Hardware

* ESP32 Development Board
* Two LEDs or relay modules
* Current-limiting resistors (for LEDs)
* Jumper wires

### Pin Configuration

* GPIO 25 – Device 1
* GPIO 32 – Device 2

### How It Works

1. Upload the code to the ESP32.
2. Power on the board.
3. Connect to the Wi-Fi network created by the ESP32.
4. Open the displayed IP address in a web browser.
5. Use the dashboard to control the connected devices.

This project is ideal for learning ESP32 networking, embedded web servers, GPIO control, and basic IoT concepts.
