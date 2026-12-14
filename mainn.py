import serial
import time
import tkinter as tk
from tkinter import messagebox
import STT as spk
import chatbot as dps
import sounddevice as sd
import numpy as np
import whisper
import os
import queue
from scipy.signal import butter, lfilter
import noisereduce as nr
from langdetect import detect


def clear_terminal():
    if os.name == 'nt':  # For Windows
        os.system('cls')
    else:  # For macOS and Linux
        os.system('clear')

def butter_bandpass(lowcut, highcut, fs, order=5):
    """Create a bandpass filter to isolate human speech frequencies."""
    nyquist = 0.5 * fs
    low = lowcut / nyquist
    high = highcut / nyquist
    b, a = butter(order, [low, high], btype='band')
    return b, a

def bandpass_filter(data, lowcut, highcut, fs, order=5):
    """Apply bandpass filter to the audio data."""
    b, a = butter_bandpass(lowcut, highcut, fs, order=order)
    y = lfilter(b, a, data)
    return y




# Global variable to store the serial connection
arduino = None

# Function to establish a persistent serial connection
def initialize_serial_connection(port):
    global arduino
    try:
        arduino = serial.Serial(port, 9600, timeout=1)
        time.sleep(2)  # Wait for the connection to stabilize
        print(f"Connected to {port}")
    except Exception as e:
        print(f"Error initializing serial connection: {e}")
        messagebox.showerror("Connection Error", f"Could not connect to {port}. Error: {e}")

# Function to send text to the Serial Monitor
def send_to_serial_monitor(text):
    global arduino
    try:
        if arduino and arduino.is_open:
            arduino.write(text.encode('utf-8'))  # Send text as bytes
            print(f"Sent to Serial Monitor: {text}")
        else:
            print("Serial connection is not open.")
            messagebox.showwarning("Connection Error", "Serial connection is not active.")
    except Exception as e:
        print(f"Error sending to Serial Monitor: {e}")

# Function to handle the "down" button click
def on_down_button_click():
    sentence = "down"
    send_to_serial_monitor(sentence)

# Function to handle the "up" button click
def on_up_button_click():
    sentence = "up"
    send_to_serial_monitor(sentence)

# Function to handle the "enter" button click
def on_enter_button_click():
    sentence = "enter"
    send_to_serial_monitor(sentence)

# Function to handle the "exit" button click
def on_exit_button_click():
    sentence = "exit"
    send_to_serial_monitor(sentence)

def record_for_transcribing():
    print("[INIT] Starting transcription system")
    send_to_serial_monitor("oooga")

    sample_rate = 16000
    chunk_duration = 5
    chunk_samples = int(chunk_duration * sample_rate)
    fixed_threshold = 0.0035

    
    model = whisper.load_model("base")
    print("[MODEL] Whisper model loaded")

    audio_queue = queue.Queue()

    def audio_callback(indata, frames, time, status):
        if status:
            print("[AUDIO CALLBACK ERROR]", status)
        print("[CALLBACK] Audio received")
        audio_queue.put(indata.copy())

    print("chunk started \n")
    

    with sd.InputStream(
        samplerate=sample_rate,
        channels=1,
        dtype='float32',
        callback=audio_callback,
        blocksize=chunk_samples
    ):
        while True:
            print("\n Waiting for new chunk...\n")
            audio_chunk = audio_queue.get()
            

            audio_data = np.squeeze(audio_chunk)

            energy = np.mean(audio_data ** 2)
            

            if energy < fixed_threshold:
                
                continue

            

            
            audio_data = bandpass_filter(audio_data, 300, 3400, sample_rate)

            
            audio_data = nr.reduce_noise(
                y=audio_data,
                sr=sample_rate,
                prop_decrease=0.3,
                stationary=True
            )

            audio_data = audio_data.astype(np.float32)

            
            result = model.transcribe(
                audio_data,
                fp16=False,
                language="en",
                initial_prompt="Command or sentence in English.",
                temperature=0.0,
                condition_on_previous_text=False
            )

            transcription = result.get("text", "").strip()
            

            if not transcription:
                
                continue

            clear_terminal()
            
            send_to_serial_monitor(transcription)

            if "exit" in transcription.lower():
                print("[EXIT] Exit command detected")
                send_to_serial_monitor("exit")
                break

    print(" Transcription stopped")





    

def ask_a_question():
    sentence1="booga"
    send_to_serial_monitor(sentence1)
    sentence=spk.speech_to_text()
    send_to_serial_monitor("You asked: "+sentence)
    answer1= dps.answer(sentence)
    
    send_to_serial_monitor(answer1)
    

def test_time():
    send_to_serial_monitor("go")


# Main function to run the GUI
if __name__ == "__main__":
    root = tk.Tk()
    root.title("Voice Assistant")
    root.geometry("420x720")
    root.resizable(False, False)

    port = "COM3"
    initialize_serial_connection(port)

    # ---------- COLORS ----------
    GRADIENT_TOP = "#4f8df7"
    GRADIENT_BOTTOM = "#7c83ff"
    CARD_WHITE = "#ffffff"
    TEXT_DARK = "#1f2937"
    TEXT_GRAY = "#6b7280"
    BTN_BLUE = "#4f8df7"
    BTN_GREEN = "#22c55e"
    BTN_RED = "#ef4444"

    FONT_TITLE = ("Segoe UI", 20, "bold")
    FONT_BODY = ("Segoe UI", 11)
    FONT_BTN = ("Segoe UI", 11, "bold")

    # ---------- GRADIENT ----------
    canvas = tk.Canvas(root, width=420, height=720, highlightthickness=0)
    canvas.pack(fill="both", expand=True)

    def draw_gradient():
        for i in range(720):
            r1, g1, b1 = root.winfo_rgb(GRADIENT_TOP)
            r2, g2, b2 = root.winfo_rgb(GRADIENT_BOTTOM)
            r = int(r1 + (r2 - r1) * i / 720)
            g = int(g1 + (g2 - g1) * i / 720)
            b = int(b1 + (b2 - b1) * i / 720)
            color = f"#{r//256:02x}{g//256:02x}{b//256:02x}"
            canvas.create_line(0, i, 420, i, fill=color)

    draw_gradient()

    # ---------- START SCREEN ----------
    start_card = tk.Frame(canvas, bg=CARD_WHITE)
    start_y = 800
    card_x = 210

    start_card.place(x=card_x, y=start_y, anchor="center", width=320, height=360)

    tk.Label(
        start_card,
        text="Voice Control",
        font=FONT_TITLE,
        fg=TEXT_DARK,
        bg=CARD_WHITE
    ).pack(pady=(40, 10))

    tk.Label(
        start_card,
        text="Simple • Smart • Hands-Free",
        font=FONT_BODY,
        fg=TEXT_GRAY,
        bg=CARD_WHITE
    ).pack(pady=(0, 40))

    def animate_card_up(y):
        if y > 360:
            start_card.place(y=y)
            root.after(8, animate_card_up, y - 15)

    def start_app():
        start_card.destroy()
        control_screen()

    tk.Button(
        start_card,
        text="Start",
        font=FONT_BTN,
        bg=BTN_BLUE,
        fg="white",
        bd=0,
        padx=60,
        pady=12,
        command=start_app
    ).pack(pady=30)

    animate_card_up(start_y)

    # ---------- CONTROL SCREEN ----------
    def control_screen():
        panel = tk.Frame(canvas, bg=CARD_WHITE)
        panel.place(x=210, y=800, anchor="center", width=340, height=540)

        tk.Label(
            panel,
            text="Control Panel",
            font=FONT_TITLE,
            fg=TEXT_DARK,
            bg=CARD_WHITE
        ).pack(pady=25)

        def action_btn(text, cmd, color):
            return tk.Button(
                panel,
                text=text,
                font=FONT_BTN,
                bg=color,
                fg="white",
                bd=0,
                padx=20,
                pady=10,
                width=22,
                command=cmd
            )

        buttons = [
            ("Move Up", on_up_button_click, BTN_BLUE),
            ("Move Down", on_down_button_click, BTN_BLUE),
            ("Enter", on_enter_button_click, BTN_BLUE),
            ("Live Transcription", record_for_transcribing, BTN_BLUE),
            ("Ask Question", ask_a_question, BTN_BLUE),
            ("Go", test_time, BTN_GREEN),
            ("Exit", on_exit_button_click, BTN_RED),
        ]

        for text, cmd, color in buttons:
            action_btn(text, cmd, color).pack(pady=6)

        def slide_up(y):
            if y > 360:
                panel.place(y=y)
                root.after(8, slide_up, y - 18)

        slide_up(800)

    # ---------- CLEAN EXIT ----------
    try:
        root.mainloop()
    finally:
        if arduino and arduino.is_open:
            arduino.close()
            print("Serial connection closed.")