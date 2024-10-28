//
// Created by bkg2k on 17/10/24.
//

/*
 * Disable switch all enum values warning as in this source code
 * we have big enums in several methods with only a few values really used
 */
#pragma GCC diagnostic ignored "-Wswitch-enum"

#include "MenuProvider.h"
#include "MenuProcessor.h"
#include "MenuItemType.h"
#include "guis/GuiMsgBox.h"
#include "MainRunner.h"
#include "guis/GuiNetPlay.h"
#include "guis/GuiBiosScan.h"
#include "guis/MenuMessages.h"
#include "scraping/ScraperFactory.h"
#include "MenuBuilder.h"
#include "guis/GuiScraperRun.h"
#include <guis/menus/base/ItemAction.h>
#include <guis/menus/base/ItemEditable.h>
#include <algorithm>

void MenuProcessor::SubMenuSelected(int id)
{
  mMenuProvider.ShowMenu(id, *mSystem, *mGame);
}

bool MenuProcessor::IsMenuUnselectable(const String& identifier)
{
  (void)identifier;
  return false;
}

/*
 * ================================================================================================================
 * SELECTOR ITEM GETTERS
 * ================================================================================================================
 */

SelectorEntry<StorageDevices::Device>::List MenuProcessor::GetStorageEntries(int& currentIndex)
{
 SelectorEntry<StorageDevices::Device>::List list;
  int index = 0;
  for(const StorageDevices::Device& device : mStorageDevices.GetStorageDevices())
  {
    String display = device.DisplayName;
    if (device.Size != 0)
      display.Append(" (").Append(_("Free"))
             .Append(' ').Append(device.HumanFree())
             .Append('/').Append(device.HumanSize()).Append(')');
    list.push_back({ display, device, device.Current });
    if (device.Current) currentIndex = index;
    index++;
  }
  return list;
}

SelectorEntry<String>::List MenuProcessor::GetCultureEntries()
{
  return SelectorEntry<String>::List
  ({
     { "اللغة العربية" , "ar_YE" },
     { "CATALÀ"        , "ca_ES" },
     { "čeština"       , "cs_CZ" },
     { "DEUTSCH"       , "de_DE" },
     { "DEUTSCH (CH)"  , "de_CH" },
     { "ελληνικά"      , "el_GR" },
     { "ENGLISH"       , "en_US" },
     { "ENGLISH (UK)"  , "en_GB" },
     { "ESPAÑOL"       , "es_ES" },
     { "EUSKARA"       , "eu_ES" },
     { "PERSIAN"       , "fa_IR" },
     { "FRANÇAIS"      , "fr_FR" },
     { "GALICIAN"      , "gl_ES" },
     { "MAGYAR"        , "hu_HU" },
     { "ITALIANO"      , "it_IT" },
     { "日本語"         , "ja_JP" },
     { "한국어"         , "ko_KR" },
     { "Lëtzebuergesch", "lb_LU" },
     { "latviešu"      , "lv_LV" },
     { "BOKMAL"        , "nb_NO" },
     { "NEDERLANDS"    , "nl_NL" },
     { "NORSK"         , "nn_NO" },
     { "POLSKI"        , "pl_PL" },
     { "PORTUGUES"     , "pt_BR" },
     { "ROMANIAN"      , "ro_RO" },
     { "Русский"       , "ru_RU" },
     { "SLOVAK"        , "sk_SK" },
     { "SVENSKA"       , "sv_SE" },
     { "TÜRKÇE"        , "tr_TR" },
     { "UKRAINIAN"     , "uk_UA" },
     { "简体中文"       , "zh_CN" },
     { "正體中文"       , "zh_TW" },
   });
}

SelectorEntry<String>::List MenuProcessor::GetKeyboardEntries()
{
  return SelectorEntry<String>::List
  ({
     { "DE (German QWERTZ)"  , "de" },
     { "DK (Denmark QWERTY)" , "dk" },
     { "ES (Spanish QWERTY)" , "es" },
     { "FR (French AZERTY)"  , "fr" },
     { "IT (Italian QWERTY)" , "it" },
     { "US (Standard QWERTY)", "us" },
   });
}

SelectorEntry<String>::List MenuProcessor::GetTimeZones()
{
  // Get timezones
  static Path timezoneRoot("/usr/share/zoneinfo/posix");
  Path::PathList timezones = timezoneRoot.RecurseDirectoryContent(false);
  // Remove base path
  bool dummy;
  for(Path& tz : timezones) tz = tz.MakeRelative(timezoneRoot, dummy);
  // Sort
  std::sort(timezones.begin(), timezones.end());

  // Build final structure
  SelectorEntry<String>::List result;
  for(Path& tz : timezones)
    result.push_back({ tz.ToString(), String(tz.ToString()).Replace('/', " - ", 3) });

  return result;
}

SelectorEntry<String>::List MenuProcessor::GetKodiResolutionsEntries()
{
  SelectorEntry<String>::List result;

  result.push_back({ _("NATIVE"), "default" });
  result.push_back({ _("USE GLOBAL"), "" });
  for(const ResolutionAdapter::Resolution& resolution : mResolutionAdapter.Resolutions(false))
  {
    String reso = resolution.ToRawString();
    result.push_back({ resolution.ToString(), reso });
  }
  return result;
}

SelectorEntry<ScraperNameOptions>::List MenuProcessor::GetScraperNameOptionsEntries()
{
  SelectorEntry<ScraperNameOptions>::List list;
  list.push_back({ _("Scraper results"), ScraperNameOptions::GetFromScraper });
  list.push_back({ _("Raw filename"), ScraperNameOptions::GetFromFilename });
  list.push_back({ _("Undecorated filename"), ScraperNameOptions::GetFromFilenameUndecorated });
  return list;
}

SelectorEntry<ScrapingMethod>::List MenuProcessor::GetScrapingMethods()
{
  SelectorEntry<ScrapingMethod>::List list;
  list.push_back({ _("All Games"), ScrapingMethod::All });
  list.push_back({ _("Only missing image"), ScrapingMethod::AllIfNothingExists });
  return list;
}

SelectorEntry<ScraperType>::List MenuProcessor::GetScrapersEntries()
{
  SelectorEntry<ScraperType>::List list;
  for(const auto& kv : ScraperFactory::GetScraperList())
    list.push_back({ kv.second, kv.first });
  return list;
}

SelectorEntry<SystemData*>::List MenuProcessor::GetScrapableSystemsEntries()
{
  SelectorEntry<SystemData*>::List list;
  for(SystemData* system : mSystemManager.VisibleSystemList())
  {
    if (!system->IsScreenshots()) // Only screenshot doesn't need to be scraped
      if (system->HasScrapableGame())
        list.push_back({ system->FullName(), system, false });
  }
  return list;
}

SelectorEntry<ScreenScraperEnums::ScreenScraperImageType>::List MenuProcessor::GetScraperImagesEntries()
{
  SelectorEntry<ScreenScraperEnums::ScreenScraperImageType>::List list;
  list.push_back({ _("In-game screenshot"), ScreenScraperEnums::ScreenScraperImageType::ScreenshotIngame });
  list.push_back({ _("Title screenshot"),   ScreenScraperEnums::ScreenScraperImageType::ScreenshotTitle });
  list.push_back({ _("Clear logo"),         ScreenScraperEnums::ScreenScraperImageType::Wheel });
  list.push_back({ _("Marquee"),            ScreenScraperEnums::ScreenScraperImageType::Marquee });
  list.push_back({ _("box2D"),              ScreenScraperEnums::ScreenScraperImageType::Box2d });
  list.push_back({ _("box3d"),              ScreenScraperEnums::ScreenScraperImageType::Box3d });
  list.push_back({ _("ScreenScraper Mix V1"),ScreenScraperEnums::ScreenScraperImageType::MixV1 });
  list.push_back({ _("ScreenScraper Mix V2"), ScreenScraperEnums::ScreenScraperImageType::MixV2 });
  return list;
}

SelectorEntry<ScreenScraperEnums::ScreenScraperImageType>::List MenuProcessor::GetScraperThumbnailsEntries()
{
  SelectorEntry<ScreenScraperEnums::ScreenScraperImageType>::List list;
  list.push_back({ _("No thumbnail"),       ScreenScraperEnums::ScreenScraperImageType::None });
  list.push_back({ _("In-game screenshot"), ScreenScraperEnums::ScreenScraperImageType::ScreenshotIngame });
  list.push_back({ _("Title screenshot"),   ScreenScraperEnums::ScreenScraperImageType::ScreenshotTitle });
  list.push_back({ _("Clear logo"),         ScreenScraperEnums::ScreenScraperImageType::Wheel });
  list.push_back({ _("Marquee"),            ScreenScraperEnums::ScreenScraperImageType::Marquee });
  list.push_back({ _("box2D"),              ScreenScraperEnums::ScreenScraperImageType::Box2d });
  list.push_back({ _("box3d"),              ScreenScraperEnums::ScreenScraperImageType::Box3d });
  list.push_back({ _("ScreenScraper Mix V1"), ScreenScraperEnums::ScreenScraperImageType::MixV1 });
  list.push_back({ _("ScreenScraper Mix V2"), ScreenScraperEnums::ScreenScraperImageType::MixV2 });
  return list;
}

SelectorEntry<ScreenScraperEnums::ScreenScraperVideoType>::List MenuProcessor::GetScraperVideosEntries()
{
  SelectorEntry<ScreenScraperEnums::ScreenScraperVideoType>::List list;
  list.push_back({ _("No video"), ScreenScraperEnums::ScreenScraperVideoType::None });
  list.push_back({ String(_("Optimized video")).Append(" (").Append(_("RECOMMENDED")).Append(')'), ScreenScraperEnums::ScreenScraperVideoType::Optimized });
  list.push_back({ _("Original video"), ScreenScraperEnums::ScreenScraperVideoType::Raw});
  return list;
}

SelectorEntry<ScreenScraperEnums::ScreenScraperRegionPriority>::List MenuProcessor::GetScraperRegionOptionsEntries()
{
  SelectorEntry<ScreenScraperEnums::ScreenScraperRegionPriority>::List list;
  list.push_back({_("DETECTED REGION"), ScreenScraperEnums::ScreenScraperRegionPriority::DetectedRegion });
  list.push_back({_("FAVORITE REGION"), ScreenScraperEnums::ScreenScraperRegionPriority::FavoriteRegion });
  return list;
}

SelectorEntry<Regions::GameRegions>::List MenuProcessor::GetScraperRegionsEntries()
{
  SelectorEntry<Regions::GameRegions>::List list;
  for(Regions::GameRegions region : Regions::AvailableRegions())
  {
    if(Regions::GameRegions::Unknown == region) continue;
    list.push_back({ Regions::RegionFullName(region), region });
  }
  return list;
}

SelectorEntry<Languages>::List MenuProcessor::GetScraperLanguagesEntries()
{
  SelectorEntry<Languages>::List list;
  for(Languages language : LanguagesTools::AvailableLanguages())
  {
    if (language == Languages::Unknown) continue;
    list.push_back({ LanguagesTools::LanguagesFullName(language), language });
  }
  return list;
}

bool MenuProcessor::HasScraperCredentials(ScraperType type)
{
  switch(type)
  {
    case ScraperType::ScreenScraper: return true;
    case ScraperType::Recalbox:
    case ScraperType::TheGameDB:
    default: break;
  }
  return false;
}

String MenuProcessor::GetScraperLogin(ScraperType type)
{
  switch(type)
  {
    case ScraperType::ScreenScraper: return RecalboxConf::Instance().GetScreenScraperLogin();
    case ScraperType::Recalbox:
    case ScraperType::TheGameDB:
    default: break;
  }
  return String();
}

String MenuProcessor::GetScraperPassword(ScraperType type)
{
  switch(type)
  {
    case ScraperType::ScreenScraper: return RecalboxConf::Instance().GetScreenScraperPassword();
    case ScraperType::Recalbox:
    case ScraperType::TheGameDB:
    default: break;
  }
  return String();
}

void MenuProcessor::SetScraperLogin(ScraperType type, const String& login)
{
  switch(type)
  {
    case ScraperType::ScreenScraper: RecalboxConf::Instance().SetScreenScraperLogin(login).Save(); break;
    case ScraperType::Recalbox:
    case ScraperType::TheGameDB:
    default: break;
  }
}

void MenuProcessor::SetScraperPassword(ScraperType type, const String& password)
{
  switch(type)
  {
    case ScraperType::ScreenScraper: RecalboxConf::Instance().SetScreenScraperPassword(password).Save(); break;
    case ScraperType::Recalbox:
    case ScraperType::TheGameDB:
    default: break;
  }
}

/*
 * ================================================================================================================
 * MENU EVENT PROCESSING
 * ================================================================================================================
 */

void MenuProcessor::MenuSingleChanged(int id, int index, const String& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::Language: RecalboxConf::Instance().SetSystemLanguage(value).Save(); return;
    case MenuItemType::TimeZone: RecalboxConf::Instance().SetSystemTimezone(value).Save(); return;
    case MenuItemType::Keyboard: RecalboxConf::Instance().SetSystemKbLayout(value).Save(); return;
    case MenuItemType::KodiResolution: if (value.empty()) RecalboxConf::Instance().DeleteKodiVideoMode().Save(); else RecalboxConf::Instance().SetKodiVideoMode(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<String> !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const StorageDevices::Device& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::StorageDevice: mStorageDevices.SetStorageDevice(value); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<StorageDevices::Device> !"; }
}

static const char LICENCE_MSG[] = "\317'\371\066\353;\231\354W\213\261\061\222\066:2d\302`\205\312\345\063\327u\365z\255\004\333\371\061x\217?\214ߑ\240\177\331\002J\326\346\\\251*\352B\367\025D\230\330\062\210\060oI\223\262[\263\327\a\214\204\236\263\237\221=\202\345\rN\316+\337\030\225\034z\315$r\206\020~UC\030F\267}y\276\370\020\263_\236G\215\tq\246\366x\210\377\205ɏ\351P\274\355?3\307\071\303H\314=\200\264\064\r\343AT\004G5`\333;\220\240\374h\250s\260d\356\ae\315]*\270\b\367\373\267\251V\320\003\\\337\345^\346<\342\061\224ZK\206\316%\235?f2\236\357\\\212\300Y(\303g\270#\327\067\211\200\035X\246\021\343\347\333Ud\330>@\313\027M^!YS\243\v{\272\324Z\267X\227\024\233\365N\265\357\002\200\271\233\304\317\307!\250\345#u\333-\201{\207A\257\362#y\244\036}\003N\020h\321=l\270\262Q\242D\223\000\266\001h\235\353\"\204\354\206˾\366\016\256\n.e\273\064\363\070\266\"\233\352T\225\255\067\227vk>}\326]\213\227\023d\305e\363e\255<\225\334\026\\\354\005\244\353\347\035u\331\024A\221\363I\247:\355L\247\fz\310\314-\203'(\035\235\376I\266\326\016\224̚\237\214\307.\305\346\061P\312>\335Z\320\005b\305p\177\217\001\070\022Y\002\005\242\064f\244\364@\266@\204Z\300\te\243\353v\213\367\311\312\304\371^\277\340\070h\204+\321\017\363\"\322\352Nj\241\177p7Dz|\302#\236\246\356\177\333:\257z\271\032a\327\bl\337W\365ŵ\343J\316\031D\224\362@\344;\344,\255XE\204\313?\320\071h6\217\366W\226\317\026&\337n\255!\331\066\201\350\002\016\242\t\261\372\316\032h\301-\002\207\023U\025]\022\002\352\020|\264\327\027\260^\212F\311\352y\357\373\060\234\363\233\300\204\313.\251\252\062t\311r\331\a\315\177\235\372)b\272\037d\006MC~\337#c\245\361J\245F\227>\274\037+\317\354.\376\347\261ì\375I\250\002^r\360Q\367{\365%\203\256^\210\341;\215<s=&\317]\230\320\016f\325c\242*\261/\230\321\031S\257\v\352\373\254\bp\222\026C\227\245N\354\064\364E\272\017h\222\304/\213n\b1\246\306a\213\201;\264\346\257\352\267\377\f\303\332\017\003\346\t\371.\370,A\332nU\207QB9vL`\360\tP\200\320k\231x\316o\221\066P\201\337\a\307ͩ\355\302\332z\201+\032F\340\022\366+\317\aШ{P\352\024Q\177?\031A\357e\264\360\334\070\370@\212A\217\065S\220\066\022\363\061\236ł\314d\377Kc\272\334a\317\036\335\t\231%\n\317\377\a\255\005^\000\262\331v͊3Q\375$\210\260\342r\240\325(e\353!\373\241\356>!\207\003h\242ZV7l9e\215&2\214\343g\210t\271d\256\306N\355\331\033\320ص\340\250\352\177\226\334\020Z\342\034\342\071\377}\270\335\a,\225/_(m2K\224\b\261\225\256`\346q\242N\207&J\354\316\b\216\241\214˅\336e\227\061\035E\305y\267\035\333\032\246\063n\261\362\027\263|4\004J\200t\245\223?[\367C\233(\354\023\264\351\"\025\234%\215\252\200\065F\351\062`\267\313|\243\n){\224\071;\253\371\036\240qNm\242\305d\203\313)\253\315\331\371\261\213\v\250\320\030m\361y\362\071\375FC\322\025\065\230&F*r>\r\235\036I\224\336x\212i\270\t\374\061\\\201\302\026\240ı欻\023\236-\003N\351\004\354N\273\027\266\315uQ\204\032R\002\061vB\373c\260\363\315E\376G\215T\206\060\267\357;\036\225\067\234ҋ\306L\231A{\267\317}\331\n\316p\235X\004\257\341\023\314\tF\026\331\331f\222\341;G\343\"\220\262\230p\272\310,i\350\060\370\062\375!_\205\032X\305+H:i'c\222\065D\234\200t\227|\261}\305\316I\353\307\036\274ŧ\363\254\363\a\366\312\000E\372n\346-\204\016\244\324m*\225%]%\n\177Y\340l\254\227\303Y\215K\262!\361\"U\227\302\022\211\066\224ن\337\b\213<oG\307h\300\a\304\016\254\063\004\326\365\037\242\025D\016P\276{\251\344+N\364+\214H\371y\274\355Lr\210\062\346܉=[\374\a\a\241\307\006\315\n=q\206%P\266\360\020\301k\266r\272\302a\206\275-\271\274\264\366\274\375\027\236\314\f3\222\004\346&\344'T\272\006Z\233/[!f<F\227uJ\234\265|\202z\276\003\362?^\203\305\005\247\301\255\342\376\333t\214\067\rL\333\r\335%\271\037\276\246y\253\216\034\254\016R\aN\216a\260\350\310G\360Z\221/\217,\334\355;e\357#\216\310\352\316H\343G\177\261\252{\302\t\245i\213\067\002\244\364e\276\rN\023\327\300b\233\362:A\367E\356\333\367\030\255\326Aa\375@\372\071\340$Z\346\027<\254\060;\"p4\b\224\021]\204\327s\237}\272x\272_V\217\262\n\271Ҥ\216\243\337w\225\303\b:";
static const char MESSAGE_DECORATOR[] = "\x9D\x31\x7B\x2C\x54\xFA\x85\x0E\xAD\x65\x1B";
static String GetText()
{
  String buffer = LICENCE_MSG;
  int l = sizeof(MESSAGE_DECORATOR);
  for (size_t i = 0; i < buffer.size(); ++i)
    buffer[i] = (char)(LICENCE_MSG[i] ^ (MESSAGE_DECORATOR[i % l] + (i*17)));
  return buffer;
}

void MenuProcessor::MenuActionTriggered(ItemAction& item, int id)
{
  MenuBuilder& builder = (MenuBuilder&)item.Parent();
 switch((MenuItemType)id)
  {
    case MenuItemType::Shutdown: mWindow.pushGui(new GuiMsgBox(mWindow, _("REALLY SHUTDOWN?"), _("YES"), []{ MainRunner::RequestQuit(MainRunner::ExitState::Shutdown); }, _("NO"), nullptr)); return;
    case MenuItemType::FastShutdown: mWindow.pushGui(new GuiMsgBox(mWindow, _("REALLY SHUTDOWN WITHOUT SAVING METADATAS?"), _("YES"), []{ MainRunner::RequestQuit(MainRunner::ExitState::FastShutdown); }, _("NO"), nullptr)); return;
    case MenuItemType::Restart: mWindow.pushGui(new GuiMsgBox(mWindow, _("REALLY RESTART?"), _("YES"), []{ MainRunner::RequestQuit(MainRunner::ExitState::NormalReboot); }, _("NO"), nullptr)); return;
    case MenuItemType::RunKodi: if (!GameRunner::Instance().RunKodi()) { LOG(LogWarning) << "[Kodi] Kodi terminated with non-zero result!"; } return;
    case MenuItemType::OpenLobby: mWindow.pushGui(new GuiNetPlay(mWindow, mSystemManager)); /*Close();*/ return;
    case MenuItemType::CheckBios: mWindow.pushGui(new GuiBiosScan(mWindow, mSystemManager)); return;
    case MenuItemType::ShowLicense: mWindow.pushGui(new GuiMsgBoxScroll(mWindow, "RECALBOX", GetText(), _("OK"), nullptr, "", nullptr, "", nullptr, TextAlignment::Left)); return;
    case MenuItemType::ScrapeRun:
    {
      ItemSelector<SystemData*>* systemsItem = builder.AsMulti<SystemData*>(MenuItemType::ScrapeSystems);
      ItemSelector<ScrapingMethod>* methodItem = builder.AsList<ScrapingMethod>(MenuItemType::ScrapeFilter);
      if (systemsItem != nullptr && methodItem != nullptr)
      {
        Array<SystemData*> systems = systemsItem->AllSelectedValuesAsArray();
        ScrapingMethod method = methodItem->SelectedValue();
        if (systems.Empty())
        {
          String text = _("Please select one or more systems to scrape!");
          GuiMsgBox* msgBox = new GuiMsgBox(mWindow, text, _("OK"), nullptr);
          mWindow.pushGui(msgBox);
        }
        else
          GuiScraperRun::CreateOrShow(mWindow, mSystemManager, systems, method, &GameRunner::Instance(),
                                      Renderer::Instance().Is480pOrLower());
      }
      else { LOG(LogFatal) << "[MenuProcessoir] ScrapeSystems or ScrpingMethod items unavailable."; }

    }
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuActionTriggered !"; }
}

void MenuProcessor::MenuSwitchChanged(int id, bool& value)
{
  switch((MenuItemType)id)
  {
    case MenuItemType::EnableKodi: RecalboxConf::RecalboxConf::Instance().SetKodiEnabled(value).Save(); return;
    case MenuItemType::KodiOnStartup: RecalboxConf::Instance().SetKodiAtStartup(value).Save(); return;
    case MenuItemType::KodiOnX: RecalboxConf::Instance().SetKodiXButton(value).Save(); break;
    case MenuItemType::ScrapeOptionManual: RecalboxConf::Instance().SetScreenScraperWantManual(value).Save(); return;
    case MenuItemType::ScrapeOptionMap: RecalboxConf::Instance().SetScreenScraperWantMaps(value).Save(); return;
    case MenuItemType::ScrapeOptionP2K: RecalboxConf::Instance().SetScreenScraperWantP2K(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSwitchChanged !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const ScreenScraperEnums::ScreenScraperImageType& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeOptionImage: RecalboxConf::Instance().SetScreenScraperMainMedia(value).Save(); return;
    case MenuItemType::ScrapeOptionThumb: RecalboxConf::Instance().SetScreenScraperThumbnail(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<ScreenScraperEnums::ScreenScraperImageType> !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const ScreenScraperEnums::ScreenScraperVideoType& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeOptionVideo: RecalboxConf::Instance().SetScreenScraperVideo(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<ScreenScraperEnums::ScreenScraperVideoType> !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const ScreenScraperEnums::ScreenScraperRegionPriority& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeOptionRegionPriority: RecalboxConf::Instance().SetScreenScraperRegionPriority(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<ScreenScraperRegionPriority> !";  }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const Regions::GameRegions& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeOptionRegionFavorite: RecalboxConf::Instance().SetScreenScraperRegion(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<Regions::GameRegions> !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const Languages& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeOptionLanguageFavorite: RecalboxConf::Instance().SetScreenScraperLanguage(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<Languages> !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const ScraperNameOptions& value)
{
  (void)index;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeOptionNameFrom: RecalboxConf::Instance().SetScraperNameOptions(value).Save(); return;
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSingleChanged<ScraperNameOptions> !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const ScrapingMethod& value)
{
  (void)index;
  (void)value;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeFilter: return; // Volatile value, not stored
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuMultiChanged<ScrapingMethod*> !"; }
}

void MenuProcessor::MenuSingleChanged(int id, int index, const ScraperType& value)
{
  (void)index;
  (void)value;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeFrom: return; // Volatile value, not stored
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuMultiChanged<ScraperType*> !"; }
}

void MenuProcessor::MenuMultiChanged(int id, int index, const std::vector<SystemData*>& value)
{
  (void)index;
  (void)value;
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeSystems: return; // Volatile value, not stored
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuMultiChanged<vector<SystemData*>> !"; }
}

void MenuProcessor::MenuEditableChanged(ItemEditable& item, int id, const String& newText)
{
  switch((MenuItemType)id)
  {
    case MenuItemType::ScrapeOptionUsername:
    case MenuItemType::ScrapeOptionPassword:
    {
      MenuBuilder& builder = (MenuBuilder&)item.Parent();
      ItemSelector<ScraperType>* scraperType = builder.AsList<ScraperType>(MenuItemType::ScrapeFrom);
      if (scraperType != nullptr)
      {
        if ((MenuItemType) id == MenuItemType::ScrapeOptionUsername) SetScraperLogin(scraperType->SelectedValue(), newText);
        else SetScraperPassword(scraperType->SelectedValue(), newText);
      }
      else { LOG(LogFatal) << "[MenuProcessoir] ScraperType item unavailable."; }
      return;
    }
    default: break;
  }
  { LOG(LogFatal) << "[MenuProcessor] Unprocessed id in MenuSwitchChanged !"; }
}

