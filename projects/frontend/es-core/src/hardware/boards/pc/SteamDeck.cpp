//
// Created by bkg2k on 02/11/2020.
//

#include <utils/os/fs/Path.h>
#include <utils/Files.h>
#include <utils/Log.h>
#include "SteamDeck.h"

#include <X11/Xlib.h>
#include <X11/extensions/Xrandr.h>

void SteamDeck::SetPerformanceGovernance(IBoardInterface::PerformanceGovernance governance)
{
  switch (governance)
  {
    case PerformanceGovernance::PowerSave:
    {
      { LOG(LogInfo) << "[Performance] Set powersaving mode"; }
      Files::SaveFile(Path(sCpuGovernancePath), "powersave");
      { LOG(LogInfo) << "[EPP] Set power mode"; }
      Files::SaveFile(Path(sEppProfilePath), "power");
      break;
    }
    case PerformanceGovernance::OnDemand:
    {
      { LOG(LogInfo) << "[Performance] Set on-demand mode"; }
      Files::SaveFile(Path(sCpuGovernancePath), "ondemand");
      { LOG(LogInfo) << "[EPP] Set balance power mode"; }
      Files::SaveFile(Path(sEppProfilePath), "ondemand");
      break;
    }
    case PerformanceGovernance::FullSpeed:
    {
      { LOG(LogInfo) << "[Performance] Set performance mode"; }
      Files::SaveFile(Path(sCpuGovernancePath), "performance");
      { LOG(LogInfo) << "[EPP] Set performance mode"; }
      Files::SaveFile(Path(sEppProfilePath), "performance");
      break;
    }
    default: break;
  }
}

void SteamDeck::SetLowestBrightness()
{
  Files::SaveFile(Path("/sys/class/backlight/amdgpu_bl0/brightness"), "0");
}

void SteamDeck::SetBrightness(int step)
{
  String maxValue = Files::LoadFile(Path("/sys/class/backlight/amdgpu_bl0/max_brightness"));
  int max = 255; // Max SD value
  (void)maxValue.Trim("\r\n").TryAsInt(max);
  int value = (step * max) / 8;
  Files::SaveFile(Path("/sys/class/backlight/amdgpu_bl0/brightness"), String(value));
}

int SteamDeck::BatteryChargePercent()
{
  static Path sBatteryCharge(Path(sBatteryCapacityPath1).Exists() ? sBatteryCapacityPath1 : sBatteryCapacityPath2);
  int charge = -1;
  (void)Files::LoadFile(sBatteryCharge).Trim('\n').TryAsInt(charge);
  return charge;
}

bool SteamDeck::IsBatteryCharging()
{
  static Path sBatteryStatus(Path(sBatteryStatusPath1).Exists() ? sBatteryStatusPath1 : sBatteryStatusPath2);
  return Files::LoadFile(sBatteryStatus).Trim('\n') == "Charging";
}

void SteamDeck::SetFrontendPerformanceGovernor()
{
  SetPerformanceGovernance(PerformanceGovernance::PowerSave);
}

void SteamDeck::PostResumeActions()
{
  system("xrandr --output eDP --rotate right --preferred");
//  String outputName = "eDP";
//  int rotation = RR_Rotate_90;
//
//  Display* dpy = XOpenDisplay(nullptr);
//  if (!dpy) throw std::runtime_error("Impossible d'ouvrir le display.");
//
//  Window root = DefaultRootWindow(dpy);
//
//  XRRScreenResources* res = XRRGetScreenResources(dpy, root);
//  if (!res) {
//    XCloseDisplay(dpy);
//    throw std::runtime_error("Impossible de récupérer les ressources de l'écran.");
//  }
//
//  // Trouver l'output demandé
//  RROutput output = None;
//  for (int i = 0; i < res->noutput; i++) {
//    XRROutputInfo* info = XRRGetOutputInfo(dpy, res, res->outputs[i]);
//    if (info && info->name && outputName == info->name) {
//      output = res->outputs[i];
//      XRRFreeOutputInfo(info);
//      break;
//    }
//    XRRFreeOutputInfo(info);
//  }
//
//  if (output == None) {
//    XRRFreeScreenResources(res);
//    XCloseDisplay(dpy);
//    throw std::runtime_error("Output " + outputName + " introuvable.");
//  }
//
//  XRROutputInfo* output_info = XRRGetOutputInfo(dpy, res, output);
//  if (!output_info) {
//    XRRFreeScreenResources(res);
//    XCloseDisplay(dpy);
//    throw std::runtime_error("Impossible d'obtenir les infos de l'output.");
//  }
//
//  // Premier mode = préféré
//  if (output_info->nmode < 1) {
//    XRRFreeOutputInfo(output_info);
//    XRRFreeScreenResources(res);
//    XCloseDisplay(dpy);
//    throw std::runtime_error("Aucun mode disponible pour l'output.");
//  }
//  RRMode preferred = output_info->modes[0];
//
//  RRCrtc crtc = output_info->crtc;
//  XRRFreeOutputInfo(output_info);
//
//  XRRCrtcInfo* crtc_info = XRRGetCrtcInfo(dpy, res, crtc);
//
//  // Appliquer la config
//  XRRSetCrtcConfig(dpy, res, crtc,
//      CurrentTime,
//      crtc_info->x, crtc_info->y,
//      preferred,
//      rotation,
//      &output, 1);
//
//  XRRFreeCrtcInfo(crtc_info);
//  XRRFreeScreenResources(res);
//  XCloseDisplay(dpy);
}
