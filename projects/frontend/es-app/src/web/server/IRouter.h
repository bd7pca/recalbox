//
// Created by bkg2k on 30/03/2020.
//
#pragma once

#include <pistache/include/pistache/router.h>
#include <pistache/include/pistache/http.h>
#include <utils/Log.h>
#include "RouteAnnotations.h"

using namespace Pistache;

class IRouter
{
  private:
    Rest::Router mRouter;

  protected:
    /*!
     * @brief Handle files
     * @param request Request object
     * @param response Response object
     */
    virtual void FileServer(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*
     * Routes
     */

    /*!
     * @brief Handle GET version
     * @param request Request object
     * @param response Response object
     */
    virtual void Versions(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET architecture
     * @param request Request object
     * @param response Response object
     */
    virtual void Architecture(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET cpu information
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemInfo(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET storage information
     * @param request Request object
     * @param response Response object
     */
    virtual void StorageInfo(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET bios download
     * @param request Request object
     * @param response Response object
     */
    virtual void BiosDownload(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET bios upload
     * @param request Request object
     * @param response Response object
     */
    virtual void BiosUpload(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get array of all system's bios
     * @param request Request object
     * @param response Response object
     */
    virtual void BiosGetAll(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get bios for the given system
     * @param request Request object
     * @param response Response object
     */
    virtual void BiosGetSystem(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get all systems
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemsGetAll(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get all active systems
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemsGetActives(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get system console svg for the given system and region
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemsResourceGetConsole(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get system controller svg for the given system and region
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemsResourceGetController(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get system controls svg for the given system and region
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemsResourceGetControls(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get system game support svg for the given system and region
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemsResourceGetGame(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get system logo svg for the given system and region
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemsResourceGetLogo(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get configuration keys
     * @param request Request object
     * @param response Response object
     */
    virtual void ConfigurationGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle POST set configuration keys
     * @param request Request object
     * @param response Response object
     */
    virtual void ConfigurationSet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle OPTIONS get configuration keys, type and validators
     * @param request Request object
     * @param response Response object
     */
    virtual void ConfigurationOptions(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle DELETE delete configuration keys
     * @param request Request object
     * @param response Response object
     */
    virtual void ConfigurationDelete(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get system configuration keys
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemConfigurationGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle POST set system configuration keys
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemConfigurationSet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle OPTIONS get system configuration keys, type and validators
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemConfigurationOptions(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle DELETE delete system configuration keys
     * @param request Request object
     * @param response Response object
     */
    virtual void SystemConfigurationDelete(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle OPTIONS get media options
     * @param request Request object
     * @param response Response object
     */
    virtual void MediaOptions(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET get media list
     * @param request Request object
     * @param response Response object
     */
    virtual void MediaGetList(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle DELETE delete media
     * @param request Request object
     * @param response Response object
     */
    virtual void MediaDelete(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle POST create screenshot
     * @param request Request object
     * @param response Response object
     */
    virtual void MediaTakeScreenshot(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get game media
     * @param request Request object
     * @param response Response object
     */
    virtual void MediaGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get screenshot media
     * @param request Request object
     * @param response Response object
     */
    virtual void MediaGetScreenshot(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get roms total count
     * @param request Request object
     * @param response Response object
     */
    virtual void RomsGetTotal(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get system roms
     * @param request Request object
     * @param response Response object
     */
    virtual void RomsGetList(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle DELETE to delete rom
     * @param request Request object
     * @param response Response object
     */
    virtual void RomsDelete(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*
     * Metadata
     */

    /*!
     * @brief Handle GET to get roms's information
     * @param request Request object
     * @param response Response object
     */
    virtual void MetadataGetInfo(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get roms's image
     * @param request Request object
     * @param response Response object
     */
    virtual void MetadataGetImage(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get roms's thumbnail
     * @param request Request object
     * @param response Response object
     */
    virtual void MetadataGetThumbnail(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get roms's video
     * @param request Request object
     * @param response Response object
     */
    virtual void MetadataGetVideo(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get roms's map
     * @param request Request object
     * @param response Response object
     */
    virtual void MetadataGetMap(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get roms's manual
     * @param request Request object
     * @param response Response object
     */
    virtual void MetadataGetManual(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*
     * Status
     */

    /*!
     * @brief Handle GET to get current system/game status
     * @param request Request object
     * @param response Response object
     */
    virtual void StatusGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*
     * Themes
     */

    /*!
     * @grief Handle GET to get theme systemview
     * @param request Request object
     * @param response Response object
     */
    virtual void ThemeSystemViewGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @grief Handle GET to get theme menuset
     * @param request Request object
     * @param response Response object
     */
    virtual void ThemeMenuSetGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @grief Handle GET to get theme iconset
     * @param request Request object
     * @param response Response object
     */
    virtual void ThemeIconSetGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @grief Handle GET to get theme gamelistview
     * @param request Request object
     * @param response Response object
     */
    virtual void ThemeGamelistViewGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @grief Handle GET to get theme colorset
     * @param request Request object
     * @param response Response object
     */
    virtual void ThemeColorSetGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @grief Handle GET to get theme gameclipview
     * @param request Request object
     * @param response Response object
     */
    virtual void ThemeGameclipViewGet(const Rest::Request& request, Http::ResponseWriter response) = 0;

    /*!
     * @brief Handle GET to get swagger route metadata
     * @param request Request object
     * @param response Response object
     */
    virtual void SwaggerRoutes(const Rest::Request& request, Http::ResponseWriter response) = 0;

  public:
    /*!
     * @brief Constructor. Set all routes
     */
    IRouter()
    {
      // Clear registry for fresh start
      RouteRegistry::Clear();
      
      // Versions
      REGISTER_ROUTE_GET("/api/versions", &IRouter::Versions, "versions", "Get version information", "Returns Recalbox version information");
      
      // Architecture
      REGISTER_ROUTE_GET("/api/architecture", &IRouter::Architecture, "architecture", "Get system architecture", "Returns the system architecture (x86_64, arm, etc.)");
      
      // Monitoring
      REGISTER_ROUTE_GET("/api/monitoring/systeminfo", &IRouter::SystemInfo, "monitoring", "Get system information", "Returns system information (CPU, memory, etc.)");
      REGISTER_ROUTE_GET("/api/monitoring/storageinfo", &IRouter::StorageInfo, "monitoring", "Get storage information", "Returns storage information (disk space, partitions, etc.)");
      
      // Bios
      REGISTER_ROUTE_GET("/api/bios", &IRouter::BiosGetAll, "bios", "Get all BIOS", "Returns information about all BIOS files");
      REGISTER_ROUTE_GET_PARAMS("/api/bios/get/*", &IRouter::BiosGetSystem, "bios", "Get BIOS for system", "Returns BIOS information for a specific system", PARAM_PATH("system", "System name (e.g., 'snes', 'psx')"));
      REGISTER_ROUTE_GET("/api/bios/download", &IRouter::BiosDownload, "bios", "Download BIOS archive", "Downloads a ZIP archive of all user BIOS files");
      REGISTER_ROUTE_POST_PARAMS("/api/bios/upload/*", &IRouter::BiosUpload, "bios", "Upload BIOS file", "Upload a BIOS file", PARAM_PATH("filename", "Name of the BIOS file to upload"));

      // Systems
      REGISTER_ROUTE_GET("/api/systems", &IRouter::SystemsGetAll, "systems", "Get all systems", "Returns information about all emulation systems");
      REGISTER_ROUTE_GET("/api/systems/getactives", &IRouter::SystemsGetActives, "systems", "Get active systems", "Returns only active systems (with games)");
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/resource/*/svg/console", &IRouter::SystemsResourceGetConsole, "systems", "Get console SVG", "Returns console SVG image for a system", PARAM_PATH("system", "System name") PARAM_PATH("region", "Region (eu, us, jp)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/resource/*/svg/controller", &IRouter::SystemsResourceGetController, "systems", "Get controller SVG", "Returns controller SVG image for a system", PARAM_PATH("system", "System name") PARAM_PATH("region", "Region (eu, us, jp)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/resource/*/svg/controls", &IRouter::SystemsResourceGetControls, "systems", "Get controls SVG", "Returns controls SVG image for a system", PARAM_PATH("system", "System name") PARAM_PATH("region", "Region (eu, us, jp)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/resource/*/svg/game", &IRouter::SystemsResourceGetGame, "systems", "Get game SVG", "Returns game SVG image for a system", PARAM_PATH("system", "System name") PARAM_PATH("region", "Region (eu, us, jp)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/resource/*/svg/logo", &IRouter::SystemsResourceGetLogo, "systems", "Get logo SVG", "Returns logo SVG image for a system", PARAM_PATH("system", "System name") PARAM_PATH("region", "Region (eu, us, jp)"));

      // Configurations
      REGISTER_ROUTE_GET_PARAMS("/api/configuration/*", &IRouter::ConfigurationGet, "configuration", "Get configuration", "Get configuration values for a namespace", PARAM_PATH("namespace", "Configuration namespace (system, emulationstation, audio, etc.)"));
      REGISTER_ROUTE_POST_PARAMS("/api/configuration/*", &IRouter::ConfigurationSet, "configuration", "Set configuration", "Set configuration values for a namespace", PARAM_PATH("namespace", "Configuration namespace"));
      REGISTER_ROUTE_OPTIONS_PARAMS("/api/configuration/*", &IRouter::ConfigurationOptions, "configuration", "Get configuration options", "Get available options for a configuration namespace", PARAM_PATH("namespace", "Configuration namespace"));
      REGISTER_ROUTE_DELETE_PARAMS("/api/configuration/*", &IRouter::ConfigurationDelete, "configuration", "Delete configuration", "Delete configuration values for a namespace", PARAM_PATH("namespace", "Configuration namespace"));
      REGISTER_ROUTE_GET_PARAMS("/api/configuration/system/*", &IRouter::SystemConfigurationGet, "configuration", "Get system configuration", "Get configuration for a specific system", PARAM_PATH("system", "System name"));
      REGISTER_ROUTE_POST_PARAMS("/api/configuration/system/*", &IRouter::SystemConfigurationSet, "configuration", "Set system configuration", "Set configuration for a specific system", PARAM_PATH("system", "System name"));
      REGISTER_ROUTE_OPTIONS_PARAMS("/api/configuration/system/*", &IRouter::SystemConfigurationOptions, "configuration", "Get system configuration options", "Get available options for a system configuration", PARAM_PATH("system", "System name"));
      REGISTER_ROUTE_DELETE_PARAMS("/api/configuration/system/*", &IRouter::SystemConfigurationDelete, "configuration", "Delete system configuration", "Delete configuration for a specific system", PARAM_PATH("system", "System name"));

      // Screenshots/Videos
      REGISTER_ROUTE_OPTIONS_PARAMS("/api/media/*", &IRouter::MediaOptions, "media", "Media options", "Get options for media operations", PARAM_PATH("mediaId", "Media file identifier"));
      REGISTER_ROUTE_GET("/api/media", &IRouter::MediaGetList, "media", "Get media list", "Returns list of all media files (screenshots, videos)");
      REGISTER_ROUTE_DELETE_PARAMS("/api/media/*", &IRouter::MediaDelete, "media", "Delete media", "Delete a media file", PARAM_PATH("mediaId", "Media file identifier"));
      REGISTER_ROUTE_POST("/api/media/takescreenshot", &IRouter::MediaTakeScreenshot, "media", "Take screenshot", "Capture a screenshot of the current screen");
      REGISTER_ROUTE_GET_PARAMS("/api/media/*", &IRouter::MediaGet, "media", "Get media", "Get a media file", PARAM_PATH("mediaId", "Media file identifier"));
      REGISTER_ROUTE_GET_PARAMS("/api/media/screenshot/*", &IRouter::MediaGetScreenshot, "media", "Get screenshot", "Get a screenshot file", PARAM_PATH("screenshotId", "Screenshot identifier"));

      // Roms
      REGISTER_ROUTE_GET("/api/roms/total", &IRouter::RomsGetTotal, "roms", "Get total ROM count", "Returns total number of ROMs across all systems");
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/roms", &IRouter::RomsGetList, "roms", "Get system ROMs", "Returns list of ROMs for a specific system", PARAM_PATH("system", "System name"));
      REGISTER_ROUTE_DELETE_PARAMS("/api/systems/*/roms", &IRouter::RomsDelete, "roms", "Delete ROMs", "Delete ROMs from a system", PARAM_PATH("system", "System name"));

      // Roms metadata
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/roms/metadata/info/*", &IRouter::MetadataGetInfo, "metadata", "Get ROM metadata", "Get metadata information for a ROM", PARAM_PATH("system", "System name") PARAM_PATH("romId", "ROM identifier (URL encoded path)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/roms/metadata/image/*", &IRouter::MetadataGetImage, "metadata", "Get ROM image", "Get main image for a ROM", PARAM_PATH("system", "System name") PARAM_PATH("romId", "ROM identifier (URL encoded path)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/roms/metadata/thumbnail/*", &IRouter::MetadataGetThumbnail, "metadata", "Get ROM thumbnail", "Get thumbnail image for a ROM", PARAM_PATH("system", "System name") PARAM_PATH("romId", "ROM identifier (URL encoded path)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/roms/metadata/video/*", &IRouter::MetadataGetVideo, "metadata", "Get ROM video", "Get video for a ROM", PARAM_PATH("system", "System name") PARAM_PATH("romId", "ROM identifier (URL encoded path)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/roms/metadata/map/*", &IRouter::MetadataGetMap, "metadata", "Get ROM map", "Get map/guide for a ROM", PARAM_PATH("system", "System name") PARAM_PATH("romId", "ROM identifier (URL encoded path)"));
      REGISTER_ROUTE_GET_PARAMS("/api/systems/*/roms/metadata/manual/*", &IRouter::MetadataGetManual, "metadata", "Get ROM manual", "Get manual/documentation for a ROM", PARAM_PATH("system", "System name") PARAM_PATH("romId", "ROM identifier (URL encoded path)"));

      // Status
      REGISTER_ROUTE_GET("/api/status", &IRouter::StatusGet, "status", "Get server status", "Returns server status information");

      // Themes
      REGISTER_ROUTE_GET_PARAMS("/api/themes/*/systemview", &IRouter::ThemeSystemViewGet, "themes", "Get theme system view", "Get system view options for a theme", PARAM_PATH("theme", "Theme name"));
      REGISTER_ROUTE_GET_PARAMS("/api/themes/*/menuset", &IRouter::ThemeMenuSetGet, "themes", "Get theme menu set", "Get menu set options for a theme", PARAM_PATH("theme", "Theme name"));
      REGISTER_ROUTE_GET_PARAMS("/api/themes/*/iconset", &IRouter::ThemeIconSetGet, "themes", "Get theme icon set", "Get icon set options for a theme", PARAM_PATH("theme", "Theme name"));
      REGISTER_ROUTE_GET_PARAMS("/api/themes/*/gamelistview", &IRouter::ThemeGamelistViewGet, "themes", "Get theme gamelist view", "Get gamelist view options for a theme", PARAM_PATH("theme", "Theme name"));
      REGISTER_ROUTE_GET_PARAMS("/api/themes/*/colorset", &IRouter::ThemeColorSetGet, "themes", "Get theme color set", "Get color set options for a theme", PARAM_PATH("theme", "Theme name"));
      REGISTER_ROUTE_GET_PARAMS("/api/themes/*/gameclipview", &IRouter::ThemeGameclipViewGet, "themes", "Get theme gameclip view", "Get gameclip view options for a theme", PARAM_PATH("theme", "Theme name"));

      // Swagger
      REGISTER_ROUTE_GET("/api/swagger/routes", &IRouter::SwaggerRoutes, "swagger", "Get API routes", "Returns OpenAPI/Swagger documentation of all API routes");

      // Default file service
      Rest::Routes::NotFound(mRouter, Rest::Routes::bind(&IRouter::FileServer, this));

      LOG(LogInfo) << "[RestAPIRouter] Router initialized";
    }

    //! Virtual destructor
    virtual ~IRouter() = default;

    /*!
     * @brief Get route handler
     * @return Route handler
     */
    std::shared_ptr<Rest::Private::RouterHandler> Handler() const { return mRouter.handler(); }
};
