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

function switchToRatio43 {
  echo 0 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-widescreen/value
}

function switchToRatio169 {
  echo 1 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-widescreen/value
}
function switchToRatioDefault {
  if cat /boot/crt/recalbox-crt-options.cfg | grep -q "options.video.widescreen = 1";then
    echo 1 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-widescreen/value
  else
    echo 0 >  /sys/devices/platform/recalboxrgbdual2/rgbd2-widescreen/value
  fi
}

function maybeMount {
  if [ ! -d /config/device-tree ];then
    mount -o remount,rw / && mkdir -p /config && mount -t configfs none /config && mount -o remount,ro /
  fi
}

maybeMount

if [[ "${1}" == "video" ]]; then
  if [[ "${2}" == "vec" ]]; then
    switchToVec
  elif [[ "${2}" == "dpi" ]]; then
    switchToDpi
  else
    if grep -q "1" /sys/devices/platform/recalboxrgbdual2/dipswitch-composite/value; then
      switchToDpi
    else
      switchToVec
    fi
  fi
elif [[ "${1}" == "ratio" ]]; then
   if [[ "${2}" == "43" ]]; then
      switchToRatio43
    elif [[ "${2}" == "169" ]]; then
      switchToRatio169
    else
      switchToRatioDefault
    fi
fi