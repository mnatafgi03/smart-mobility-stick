import serial
import time
import requests
import gpsd
from twilio.rest import Client

# Twilio credentials (replace with your own)
TWILIO_SID   = "your_account_sid"
TWILIO_TOKEN = "your_auth_token"
TWILIO_FROM  = "whatsapp:+14155238886"
GUARDIAN_NUM = "whatsapp:+961XXXXXXXX"  # guardian's number

# Serial port connected to Arduino
SERIAL_PORT = "/dev/ttyUSB0"  # change to COM port on Windows e.g. "COM3"
BAUD_RATE   = 9600

def get_gps_location():
    try:
        gpsd.connect()
        packet = gpsd.get_current()
        if packet.mode >= 2:
            return packet.lat, packet.lon
    except Exception:
        pass
    return None, None

def send_whatsapp_alert(lat, lon):
    client = Client(TWILIO_SID, TWILIO_TOKEN)

    if lat and lon:
        maps_link = f"https://maps.google.com/?q={lat},{lon}"
        message = (
            f"EMERGENCY ALERT\n"
            f"Your relative needs help!\n"
            f"Current location: {maps_link}"
        )
    else:
        message = (
            "EMERGENCY ALERT\n"
            "Your relative pressed the emergency button.\n"
            "GPS location unavailable — please call them immediately."
        )

    client.messages.create(
        body=message,
        from_=TWILIO_FROM,
        to=GUARDIAN_NUM
    )
    print("Emergency WhatsApp message sent.")

def monitor_serial():
    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
        print("Monitoring stick... Press Ctrl+C to stop.")
        while True:
            line = ser.readline().decode("utf-8").strip()
            if line:
                print(f"[Arduino] {line}")
                if line == "EMERGENCY":
                    print("Emergency detected! Getting GPS and sending alert...")
                    lat, lon = get_gps_location()
                    send_whatsapp_alert(lat, lon)
    except serial.SerialException as e:
        print(f"Serial error: {e}")
    except KeyboardInterrupt:
        print("Stopped monitoring.")

if __name__ == "__main__":
    monitor_serial()
