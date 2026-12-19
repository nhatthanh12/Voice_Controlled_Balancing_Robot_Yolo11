[Unit]
Description=YOLO Auto Start Detection and Voice Output
After=multi-user.target sound.target

[Service]
Type=simple
User=thanh
WorkingDirectory=/home/thanh/yolo
ExecStart=/home/thanh/yolo/venv/bin/python3 /home/thanh/yolo/yolo_detect.py --model=yolo11n_ncnn_model --source=picamera0 --resolution=640x480
Restart=on-failure
RestartSec=5
Environment=DISPLAY=:0
Environment=XAUTHORITY=/home/thanh/.Xauthority
Environment=PULSE_SERVER=unix:/run/user/1000/pulse/native

[Install]
WantedBy=multi-user.target