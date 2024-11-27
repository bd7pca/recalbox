#!/bin/bash

function switchToVec {
  dtoverlay -r recalboxrgbdual2-video
  echo 1 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-rgblanking/value
  echo 1 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-composite/value
  dtoverlay recalboxrgbdual2-video vec
  mpv --vo=drm --drm-connector=2.Composite-1  --drm-mode=help
}

function switchToDpi {
  dtoverlay -r recalboxrgbdual2-video
  echo 0 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-rgblanking/value
  echo 0 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-composite/value
  dtoverlay recalboxrgbdual2-video dpi
  mpv --vo=drm --drm-connector=2.Composite-1  --drm-mode=help
}

if [[ "${1}" == "vec" ]]; then
  switchToVec
elif [[ "${1}" == "dpi" ]]; then
  switchToDpi
else
  if grep -q "1" /sys/devices/platform/recalboxrgbdual2/dipswitch-composite/value; then
    switchToDpi
  else
    switchToVec
  fi
fi