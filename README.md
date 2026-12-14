# Nava_Drishti
Arduino configuration code along with interface and bluetooth transmission files essential for operating the visual aid device Nava Drishti

Nava Drishti 👓

Assistive Smart Glasses for Real-Time Speech Transcription

Nava Drishti is an assistive technology project designed to make verbal communication more accessible for individuals with hearing impairments. It combines embedded systems, wireless communication, and AI-powered speech recognition to convert spoken language into readable text.

The system uses speech recognition technology to transcribe audio into text, which can then be displayed through a compact OLED interface integrated into the glasses.

🎯 Project Objectives

Develop an affordable, portable assistive communication device.

Convert spoken language into readable text using speech recognition.

Integrate embedded hardware with AI-based software.

Provide a compact and accessible visual interface for displaying transcriptions.

⚙️ Technologies & Components

Hardware

Arduino Mega 2560

HC-05 Bluetooth Module

SSD1306 OLED Display (I2C, 0x3C)

Smart Glasses Frame

Supporting electronic components and wiring

Software

Python

OpenAI Whisper (Base Model)

Arduino IDE

Serial Communication

Bluetooth Communication

🏗️ System Architecture

The project combines an embedded hardware setup with a Python-based speech recognition system.

Audio Processing: Speech is processed using the Whisper Base speech recognition model.

Speech-to-Text Conversion: The Python application processes audio at a 16 kHz sampling rate and generates text transcriptions.

Wireless Communication: The HC-05 Bluetooth module provides wireless serial communication.

Text Display: The Arduino interfaces with the SSD1306 OLED display to present the transcribed text.

🔌 Hardware Configuration

Component

Configuration

Microcontroller

Arduino Mega 2560

Bluetooth

HC-05

Bluetooth Baud Rate

9600

OLED Display

SSD1306

Display Interface

I2C

OLED Address

0x3C

💻 Software Configuration

Python environment for speech recognition.

Whisper Base model for transcription.

Audio sampling rate: 16,000 Hz.

Serial communication through COM7 (Windows configuration).

Note: COM7 is a machine-specific configuration and may need to be changed depending on the connected device.

🚀 Getting Started

1. Clone the Repository

git clone <YOUR_REPOSITORY_URL>
cd Nava-Drishti

2. Set Up Python

python -m venv venv

Activate the virtual environment:

Windows:

venv\Scripts\activate

Install the required dependencies:

pip install openai-whisper
pip install pyserial
pip install sounddevice

Additional dependencies may be required depending on the audio-processing implementation.

3. Hardware Setup

Connect the SSD1306 OLED display to the Arduino Mega using I2C.

Configure the HC-05 Bluetooth module for serial communication.

Upload the Arduino firmware using the Arduino IDE.

Pair the Bluetooth module with the computer.

4. Run the Application

Configure the appropriate serial port and execute the Python application:

python main.py

Replace main.py with the actual entry-point filename if different.

5. Replace the placeholder with your groq api in chatbot.py file

🔮 Future Improvements

Improve transcription speed and reduce processing latency.

Implement continuous speech recognition.

Optimize the device for portability and battery efficiency.

Improve text formatting and display readability.

Explore offline processing and standalone operation.

Improve the overall ergonomics and usability of the glasses.

👥 Project Information

Project Name: Nava Drishti
Domain: Assistive Technology | Embedded Systems | Artificial Intelligence
Core Areas: Arduino, Python, Bluetooth Communication, Speech Recognition

Technology should make communication accessible to everyone. Nava Drishti aims to bridge the communication gap through affordable and intelligent assistive technology.
