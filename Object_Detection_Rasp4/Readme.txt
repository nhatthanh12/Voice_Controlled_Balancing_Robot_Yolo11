Install for espeak, export NCNN
python3 detect_speak.py --model yolo11n_ncnn_model --source usb0 --resolution 640x480 --thresh 0.5

Component List: Raspberry Pi4 or higher, inmp441, max98357a, a small speaker, raspberry camera

Connect: 
max98357a Vin to Raspbery Pi 5V Power
max98357a GND to Raspbery Pi Ground
max98357a DIN to Raspbery Pi GPIO 21
max98357a BCLK to Raspbery Pi GPIO 18
max98357a LRCLK to Raspbery Pi GPIO 19


Link how to connect Raspberry with max98357a and install: https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/raspberry-pi-usage