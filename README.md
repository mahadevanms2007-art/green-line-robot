# Green Line Follower Robot

Raspberry Pi 4 + Arduino Uno + L298N motor driver + USB webcam + HC-SR04 ultrasonic sensor.

- Follows green tape using HSV thresholding and dual-band centroid tracking (no ML)
- Drives forward with slight proportional steering while centred
- Stops and performs short pivot nudges to recentre if drift exceeds tolerance
- Stops immediately on missing green tape, missing camera frames, recentre timeout (12 s), or obstacles under 20 cm

## Layout

```text
green-line-robot/
├── pi/
│   ├── green_go.py                  # Vision loop, MJPEG live view, and Uno serial control
│   └── cam_setup.sh                 # Locks Logitech C270 manual exposure for steady ~30 fps
├── arduino/
│   ├── robot_slave/robot_slave.ino  # Serial motor + HC-SR04 safety slave (115200 baud)
│   └── motor_test/motor_test.ino    # Standalone motor & polarity verification sketch
├── .gitignore
└── README.md
```

## Arduino Uno Wiring

| Signal | Pin |
| ------ | --- |
| ENA    | D5  |
| ENB    | D6  |
| IN1    | D7  |
| IN2    | D8  |
| IN3    | D9  |
| IN4    | D10 |
| ECHO   | D11 |
| TRIG   | D12 |

Remove the ENA/ENB jumper caps on the L298N and share GND between the battery, L298N, and Arduino Uno.

## Serial Protocol (`115200` baud, newline-terminated)

- `P` -> `PONG`
- `M,<left>,<right>,<duration_ms>` -> drive motors (`duration_ms` clamped to `1..2000`, blocked if obstacle `< 20 cm`)
- `S` -> stop motors
- `D` -> `D,<cm>`

## Setup and Run (Raspberry Pi)

1. Upload `arduino/robot_slave/robot_slave.ino` to the Arduino Uno and connect it to the Pi over USB.
2. Lock the webcam exposure before starting:

```bash
chmod +x pi/cam_setup.sh
./pi/cam_setup.sh
```

3. Run the controller:

```bash
source ~/mlenv/bin/activate
python3 pi/green_go.py --camera /dev/v4l/by-id/<your-webcam>-video-index0
```

4. Open the live view at `http://<pi-ip>:8080` (camera feed on the left, green mask on the right).
