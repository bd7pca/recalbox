//
// Created by bkg2k on 16/10/24.
//
#pragma once

enum class MenuItemType
{
  // Special error type
  _Error_,
  // Regular type
  RecalboxVersion,
  UsedShare,
  StorageDevice,
  DeviceList,
  Language,
  TimeZone,
  Keyboard,
  Shutdown,
  FastShutdown,
  Restart,
  RunKodi,
  OpenLobby,
  EnableKodi,
  KodiResolution,
  KodiOnStartup,
  KodiOnX,
  CheckBios,
  ShowLicense,
  ScrapeFrom,
  ScrapeAuto,
  ScrapeOptionNameFrom,
  ScrapeOptionImage,
  ScrapeOptionVideo,
  ScrapeOptionThumb,
  ScrapeOptionRegionPriority,
  ScrapeOptionRegionFavorite,
  ScrapeOptionLanguageFavorite,
  ScrapeOptionManual,
  ScrapeOptionMap,
  ScrapeOptionP2K,
  ScrapeOptionUsername,
  ScrapeOptionPassword,
  ScrapeFilter,
  ScrapeSystems,
  ScrapeRun,
};