//
// Created for unified route registration (Pistache + Swagger)
// This file provides macros to register routes in both Pistache router and Swagger documentation
//
#pragma once

#include "RouteRegistry.h"

#include <pistache/include/pistache/router.h>
using namespace Pistache;

/*!
 * @brief Unified route registration macros
 * These macros register routes in both Pistache router and RouteRegistry for automatic Swagger generation
 */

// Internal helper to register in RouteRegistry
#define _REGISTER_SWAGGER_ROUTE(method, path, tag, summary, description) \
  RouteRegistry::RegisterRoute(RouteRegistry::RouteMetadata(method, path, tag, summary, description))

// Internal helper with parameters
#define _REGISTER_SWAGGER_ROUTE_WITH_PARAMS(method, path, tag, summary, description, ...) \
  RouteRegistry::RegisterRoute( \
    RouteRegistry::RouteMetadata(method, path, tag, summary, description) \
    __VA_ARGS__ \
  )

/*!
 * @brief Register a GET route
 * @param path Route path (e.g., "/api/versions")
 * @param handler Handler method pointer (e.g., &IRouter::Versions)
 * @param tag Swagger tag for grouping
 * @param summary Short description
 * @param description Detailed description
 */
#define REGISTER_ROUTE_GET(path, handler, tag, summary, description) \
  do { \
    Rest::Routes::Get(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE(RouteRegistry::Method::GET, path, tag, summary, description); \
  } while(0)

/*!
 * @brief Register a POST route
 */
#define REGISTER_ROUTE_POST(path, handler, tag, summary, description) \
  do { \
    Rest::Routes::Post(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE(RouteRegistry::Method::POST, path, tag, summary, description); \
  } while(0)

/*!
 * @brief Register a DELETE route
 */
#define REGISTER_ROUTE_DELETE(path, handler, tag, summary, description) \
  do { \
    Rest::Routes::Delete(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE(RouteRegistry::Method::DELETE, path, tag, summary, description); \
  } while(0)

/*!
 * @brief Register an OPTIONS route
 */
#define REGISTER_ROUTE_OPTIONS(path, handler, tag, summary, description) \
  do { \
    Rest::Routes::Options(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE(RouteRegistry::Method::OPTIONS, path, tag, summary, description); \
  } while(0)

/*!
 * @brief Register a PUT route
 */
#define REGISTER_ROUTE_PUT(path, handler, tag, summary, description) \
  do { \
    Rest::Routes::Put(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE(RouteRegistry::Method::PUT, path, tag, summary, description); \
  } while(0)

// Versions with path parameters
#define REGISTER_ROUTE_GET_PARAMS(path, handler, tag, summary, description, ...) \
  do { \
    Rest::Routes::Get(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE_WITH_PARAMS(RouteRegistry::Method::GET, path, tag, summary, description, __VA_ARGS__); \
  } while(0)

#define REGISTER_ROUTE_POST_PARAMS(path, handler, tag, summary, description, ...) \
  do { \
    Rest::Routes::Post(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE_WITH_PARAMS(RouteRegistry::Method::POST, path, tag, summary, description, __VA_ARGS__); \
  } while(0)

#define REGISTER_ROUTE_DELETE_PARAMS(path, handler, tag, summary, description, ...) \
  do { \
    Rest::Routes::Delete(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE_WITH_PARAMS(RouteRegistry::Method::DELETE, path, tag, summary, description, __VA_ARGS__); \
  } while(0)

#define REGISTER_ROUTE_OPTIONS_PARAMS(path, handler, tag, summary, description, ...) \
  do { \
    Rest::Routes::Options(mRouter, path, Rest::Routes::bind(handler, this)); \
    _REGISTER_SWAGGER_ROUTE_WITH_PARAMS(RouteRegistry::Method::OPTIONS, path, tag, summary, description, __VA_ARGS__); \
  } while(0)

// Helper for adding path parameters
#define PARAM_PATH(name, desc) .addPathParameter(name, desc)
#define PARAM_QUERY(name, required, desc) .addQueryParameter(name, required, desc)

