//
// Created by automatic swagger generation system
//
#pragma once

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <utils/String.h>
#include <utils/json/JSONBuilder.h>

/*!
 * @brief Route registry for automatic Swagger documentation generation
 */
class RouteRegistry
{
public:
  //! HTTP Method enumeration
  enum class Method
  {
    GET,
    POST,
    PUT,
    DELETE,
    PATCH,
    OPTIONS,
    HEAD
  };

  //! Parameter location
  enum class ParameterLocation
  {
    Path,
    Query,
    Header,
    Body
  };

  //! Route parameter definition
  struct Parameter
  {
    String name;
    ParameterLocation location;
    bool required;
    String description;
    String type; // string, integer, boolean, etc.

    Parameter(const String& n, ParameterLocation loc, bool req, const String& desc = "", const String& t = "string")
      : name(n), location(loc), required(req), description(desc), type(t) {}
  };

  //! Route metadata
  struct RouteMetadata
  {
    Method method;
    String path;
    String tag;
    String summary;
    String description;
    std::vector<Parameter> parameters;

    RouteMetadata(Method m, const String& p, const String& t, const String& s = "", const String& d = "")
      : method(m), path(p), tag(t), summary(s), description(d) {}

    RouteMetadata& addParameter(const Parameter& param)
    {
      parameters.push_back(param);
      return *this;
    }

    RouteMetadata& addPathParameter(const String& name, const String& desc = "")
    {
      parameters.emplace_back(name, ParameterLocation::Path, true, desc);
      return *this;
    }

    RouteMetadata& addQueryParameter(const String& name, bool required = false, const String& desc = "")
    {
      parameters.emplace_back(name, ParameterLocation::Query, required, desc);
      return *this;
    }
  };

private:
  //! Route storage
  std::vector<RouteMetadata> mRoutes;

  //! Singleton instance
  static RouteRegistry& Instance()
  {
    static RouteRegistry instance;
    return instance;
  }

  RouteRegistry() = default;

public:
  /*!
   * @brief Register a new route
   * @param metadata Route metadata
   */
  static void RegisterRoute(const RouteMetadata& metadata)
  {
    Instance().mRoutes.push_back(metadata);
  }

  /*!
   * @brief Get all registered routes
   * @return Vector of route metadata
   */
  static const std::vector<RouteMetadata>& GetRoutes()
  {
    return Instance().mRoutes;
  }

  /*!
   * @brief Clear all routes (useful for testing)
   */
  static void Clear()
  {
    Instance().mRoutes.clear();
  }

  /*!
   * @brief Generate Swagger/OpenAPI JSON from registered routes
   * @return JSON string representation
   */
  static JSONBuilder GenerateSwaggerJSON()
  {
    JSONBuilder json;
    json.Open().OpenArray("routes");

    for (const auto& route : GetRoutes())
    {
      json.OpenObject(nullptr)
          .Field("method", MethodToString(route.method))
          .Field("path", route.path)
          .Field("tag", route.tag);

      if (!route.summary.empty())
        json.Field("summary", route.summary);

      if (!route.description.empty())
        json.Field("description", route.description);

      if (!route.parameters.empty())
      {
        json.OpenArray("parameters");
        for (const auto& param : route.parameters)
        {
          json.OpenObject(nullptr)
              .Field("name", param.name)
              .Field("in", ParameterLocationToString(param.location))
              .Field("required", param.required);

          if (!param.description.empty())
            json.Field("description", param.description);

          json.Field("type", param.type)
              .CloseObject();
        }
        json.CloseArray();
      }

      json.CloseObject();
    }

    json.CloseArray().Close();
    return json;
  }

  /*!
   * @brief Convert Method enum to string
   * @param method Method enum
   * @return String representation
   */
  static const char* MethodToString(Method method)
  {
    switch (method)
    {
      case Method::GET: return "GET";
      case Method::POST: return "POST";
      case Method::PUT: return "PUT";
      case Method::DELETE: return "DELETE";
      case Method::PATCH: return "PATCH";
      case Method::OPTIONS: return "OPTIONS";
      case Method::HEAD: return "HEAD";
      default: return "UNKNOWN";
    }
  }

  /*!
   * @brief Convert ParameterLocation enum to string
   * @param location Parameter location enum
   * @return String representation
   */
  static const char* ParameterLocationToString(ParameterLocation location)
  {
    switch (location)
    {
      case ParameterLocation::Path: return "path";
      case ParameterLocation::Query: return "query";
      case ParameterLocation::Header: return "header";
      case ParameterLocation::Body: return "body";
      default: return "unknown";
    }
  }
};

// Helper class for automatic route registration
class RouteRegistrar
{
public:
  RouteRegistrar(const RouteRegistry::RouteMetadata& metadata)
  {
    RouteRegistry::RegisterRoute(metadata);
  }
};

// Macros for easy route annotation
#define ROUTE_GET(path, tag, summary, description) \
  RouteRegistry::RouteMetadata(RouteRegistry::Method::GET, path, tag, summary, description)

#define ROUTE_POST(path, tag, summary, description) \
  RouteRegistry::RouteMetadata(RouteRegistry::Method::POST, path, tag, summary, description)

#define ROUTE_DELETE(path, tag, summary, description) \
  RouteRegistry::RouteMetadata(RouteRegistry::Method::DELETE, path, tag, summary, description)

#define ROUTE_OPTIONS(path, tag, summary, description) \
  RouteRegistry::RouteMetadata(RouteRegistry::Method::OPTIONS, path, tag, summary, description)

#define ROUTE_PUT(path, tag, summary, description) \
  RouteRegistry::RouteMetadata(RouteRegistry::Method::PUT, path, tag, summary, description)

