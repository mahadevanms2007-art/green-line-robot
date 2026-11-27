#!/usr/bin/env bash
D=/dev/v4l/by-id/usb-046d_0825_674505E0-video-index0
v4l2-ctl -d "$D" --set-ctrl=exposure_dynamic_framerate=0
v4l2-ctl -d "$D" --set-ctrl=auto_exposure=1
v4l2-ctl -d "$D" --set-ctrl=exposure_time_absolute=120
