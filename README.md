Control Relay module using ESP32.

Required:
ESP32 - Wifi enabled.
Relay module.

Setup:
Connect Vcc, Ground to the relay module. 
GPIO Pin : 25 is being used here to send inputs to the relay module.

Directory Structure:
firmware : This directory has .ino files that can be compiled using Arduino IDE and uploaded to ESP32. 
           Different files grant different capabilities.



Initial Capability: 
relay_controller_v1.ino : Turn relay on/off every 2 seconds.

v2:
relay_controller_v2.ino : A simple ESP32-based relay controller that allows you to switch a relay ON and OFF through a web browser over Wi-Fi.

How to Use
Flash the firmware onto the ESP32.
Power on the ESP32.
Connect your phone or computer to the ESP32 Wi-Fi network.
Open a browser and navigate to:
http://192.168.4.1

Use the ON/OFF buttons to control the relay.


