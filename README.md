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
