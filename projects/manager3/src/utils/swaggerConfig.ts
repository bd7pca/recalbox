/**
 * @author Pit64
 */

interface RouteMetadata {
  method: string;
  path: string;
  tag: string;
  parameters?: Array<{
    name: string;
    in: string;
    required: boolean;
  }>;
}

interface BackendRoutesResponse {
  routes: RouteMetadata[];
}

// Map route paths to their translation keys and descriptions
const routeTranslationMap: Record<string, {
  summaryKey: string;
  descriptionKey?: string;
  paramKeys?: Record<string, string>;
}> = {
  '/api/versions': { summaryKey: 'Get version informations' },
  '/api/architecture': { summaryKey: 'Get architecture informations' },
  '/api/monitoring/systeminfo': {
    summaryKey: 'Get system informations',
    descriptionKey: 'Informations on the CPU and other hardware components'
  },
  '/api/monitoring/storageinfo': {
    summaryKey: 'Get storage informations',
    descriptionKey: 'Informations on the disk space and storage'
  },
  '/api/bios': {
    summaryKey: 'Get all BIOS',
    descriptionKey: 'Get the list of all BIOS'
  },
  '/api/bios/get/{system}': {
    summaryKey: 'Get BIOS for a system',
    descriptionKey: 'Get the BIOS for the specified system',
    paramKeys: { system: 'System name' }
  },
  '/api/bios/download': {
    summaryKey: 'Download a BIOS',
    descriptionKey: 'Download a BIOS file'
  },
  '/api/bios/upload/{filename}': {
    summaryKey: 'Upload a BIOS',
    descriptionKey: 'Upload a BIOS file',
    paramKeys: { filename: 'File name' }
  },
  '/api/systems': {
    summaryKey: 'Get all systems',
    descriptionKey: 'Get the list of all emulation systems'
  },
  '/api/systems/getactives': {
    summaryKey: 'Get active systems',
    descriptionKey: 'Get the list of active emulation systems'
  },
  '/api/systems/{system}/resource/{region}/svg/console': {
    summaryKey: 'Get the console image for a system',
    descriptionKey: 'Get the console image for the specified system and region',
    paramKeys: { system: 'System name', region: 'Region (eu, jp, us, etc.)' }
  },
  '/api/systems/{system}/resource/{region}/svg/controller': {
    summaryKey: 'Get the controller image for a system',
    descriptionKey: 'Get the controller image for the specified system and region',
    paramKeys: { system: 'System name', region: 'Region (eu, jp, us, etc.)' }
  },
  '/api/systems/{system}/resource/{region}/svg/controls': {
    summaryKey: 'Get the controls image for a system',
    descriptionKey: 'Get the controls image for the specified system and region',
    paramKeys: { system: 'System name', region: 'Region (eu, jp, us, etc.)' }
  },
  '/api/systems/{system}/resource/{region}/svg/game': {
    summaryKey: 'Get the game image for a system',
    descriptionKey: 'Get the game image for the specified system and region',
    paramKeys: { system: 'System name', region: 'Region (eu, jp, us, etc.)' }
  },
  '/api/systems/{system}/resource/{region}/svg/logo': {
    summaryKey: 'Get the logo image for a system',
    descriptionKey: 'Get the logo image for the specified system and region',
    paramKeys: { system: 'System name', region: 'Region (eu, jp, us, etc.)' }
  },
  '/api/configuration/{key}': {
    summaryKey: 'Get a configuration',
    descriptionKey: 'Get the configuration values for the specified key',
    paramKeys: { key: 'Configuration key' }
  },
  '/api/configuration/system/{system}': {
    summaryKey: 'Get a system configuration',
    descriptionKey: 'Get the configuration values for the specified system',
    paramKeys: { system: 'System name' }
  },
  '/api/media': {
    summaryKey: 'Get all media',
    descriptionKey: 'Get the list of all media'
  },
  '/api/media/{mediaId}': {
    summaryKey: 'Get a media',
    descriptionKey: 'Get the specified media',
    paramKeys: { mediaId: 'Media file name' }
  },
  '/api/media/takescreenshot': {
    summaryKey: 'Take a screenshot',
    descriptionKey: 'Take a screenshot'
  },
  '/api/media/screenshot/{screenshotId}': {
    summaryKey: 'Get a screenshot',
    descriptionKey: 'Get the specified screenshot',
    paramKeys: { screenshotId: 'Screenshot / video file name' }
  },
  '/api/roms/total': {
    summaryKey: 'Get the total number of ROMs',
    descriptionKey: 'Get the total number of ROMs in the system'
  },
  '/api/systems/{system}/roms': {
    summaryKey: 'Get the ROMs for a system',
    descriptionKey: 'Get the list of ROMs for the specified system',
    paramKeys: { system: 'System name' }
  },
  '/api/systems/{system}/roms/metadata/info/{romId}': {
    summaryKey: 'Get the information for a ROM',
    descriptionKey: 'Get the information for the specified ROM',
    paramKeys: { system: 'System name', romId: 'ROM file name' }
  },
  '/api/systems/{system}/roms/metadata/image/{romId}': {
    summaryKey: 'Get the image for a ROM',
    descriptionKey: 'Get the image for the specified ROM',
    paramKeys: { system: 'System name', romId: 'ROM file name' }
  },
  '/api/systems/{system}/roms/metadata/thumbnail/{romId}': {
    summaryKey: 'Get the thumbnail for a ROM',
    descriptionKey: 'Get the thumbnail for the specified ROM',
    paramKeys: { system: 'System name', romId: 'ROM file name' }
  },
  '/api/systems/{system}/roms/metadata/video/{romId}': {
    summaryKey: 'Get the video for a ROM',
    descriptionKey: 'Get the video for the specified ROM',
    paramKeys: { system: 'System name', romId: 'ROM file name' }
  },
  '/api/systems/{system}/roms/metadata/map/{romId}': {
    summaryKey: 'Get the map for a ROM',
    descriptionKey: 'Get the map for the specified ROM',
    paramKeys: { system: 'System name', romId: 'ROM file name' }
  },
  '/api/systems/{system}/roms/metadata/manual/{romId}': {
    summaryKey: 'Get the manual for a ROM',
    descriptionKey: 'Get the manual for the specified ROM',
    paramKeys: { system: 'System name', romId: 'ROM file name' }
  },
  '/api/status': {
    summaryKey: 'Get the current status',
    descriptionKey: 'Get the current status of the system/game'
  },
  '/api/themes/{theme}/systemview': {
    summaryKey: 'Get the system view for a theme',
    descriptionKey: 'Get the system view for the specified theme',
    paramKeys: { theme: 'Theme folder name' }
  },
  '/api/themes/{theme}/menuset': {
    summaryKey: 'Get the menuset for a theme',
    descriptionKey: 'Get the menuset for the specified theme',
    paramKeys: { theme: 'Theme folder name' }
  },
  '/api/themes/{theme}/iconset': {
    summaryKey: 'Get the iconset for a theme',
    descriptionKey: 'Get the iconset for the specified theme',
    paramKeys: { theme: 'Theme folder name' }
  },
  '/api/themes/{theme}/gamelistview': {
    summaryKey: 'Get the game list view for a theme',
    descriptionKey: 'Get the game list view for the specified theme',
    paramKeys: { theme: 'Theme folder name' }
  },
  '/api/themes/{theme}/colorset': {
    summaryKey: 'Get the colorset for a theme',
    descriptionKey: 'Get the colorset for the specified theme',
    paramKeys: { theme: 'Theme folder name' }
  },
  '/api/themes/{theme}/gameclipview': {
    summaryKey: 'Get the game clip view for a theme',
    descriptionKey: 'Get the game clip view for the specified theme',
    paramKeys: { theme: 'Theme folder name' }
  },
};

// Helper to build operation spec for a route
function buildOperationSpec(route: RouteMetadata): any {
  const config = routeTranslationMap[route.path];
  if (!config) {
    return {
      tags: [route.tag],
      summary: route.path,
      responses: {
        200: {
          description: 'Success',
        },
      },
    };
  }

  const operation: any = {
    tags: [route.tag],
    summary: config.summaryKey,
    responses: {
      200: {
        description: 'Success',
      },
    },
  };

  if (config.descriptionKey) {
    operation.description = config.descriptionKey;
  }

  // Add parameters if present
  if (route.parameters && route.parameters.length > 0) {
    operation.parameters = route.parameters.map(param => ({
      name: param.name,
      in: param.in,
      required: param.required,
      schema: {
        type: 'string',
      },
      description: config.paramKeys?.[param.name] ? config.paramKeys[param.name] : param.name,
    }));
  }

  // Add special handling for specific routes
  if (route.path === '/api/bios/upload/{filename}' && route.method === 'POST') {
    operation.requestBody = {
      required: true,
      content: {
        'multipart/form-data': {
          schema: {
            type: 'object',
            properties: {
              file: {
                type: 'string',
                format: 'binary',
              },
            },
          },
        },
      },
    };
  }

  if (route.path.includes('/api/configuration/') && route.method === 'POST') {
    operation.requestBody = {
      required: true,
      content: {
        'application/json': {
          schema: {
            type: 'object',
          },
        },
      },
    };
  }

  if (route.path === '/api/systems/{system}/roms' && route.method === 'DELETE') {
    operation.requestBody = {
      required: true,
      content: {
        'application/json': {
          schema: {
            type: 'object',
            properties: {
              roms: {
                type: 'array',
                items: {
                  type: 'string',
                },
              },
            },
          },
        },
      },
    };
  }

  // Add content type for SVG responses
  if (route.path.includes('/svg/')) {
    operation.responses[200].content = {
      'image/svg+xml': {
        schema: {
          type: 'string',
        },
      },
    };
  }

  return operation;
}

export async function generateOpenApiSpec() {
  try {
    // Fetch routes from backend
    const response = await fetch(`${process.env.API_URL}/swagger/routes`);
    const data: BackendRoutesResponse = await response.json();

    // Build paths object from backend data
    const paths: Record<string, any> = {};

    data.routes.forEach(route => {
      if (!paths[route.path]) {
        paths[route.path] = {};
      }

      const method = route.method.toLowerCase();
      paths[route.path][method] = buildOperationSpec(route);
    });

    return {
      openapi: '3.0.0',
      info: {
        title: 'Recalbox API',
        description: 'API for Recalbox management',
        version: '1.0.0',
      },
      servers: [
        {
          url: process.env.API_URL?.replace('/api', ''),
          description: 'Local Recalbox server',
        },
      ],
      tags: [
        {
          name: 'versions',
          description: 'Version information',
        },
        {
          name: 'architecture',
          description: 'System architecture information',
        },
        {
          name: 'monitoring',
          description: 'System monitoring and storage',
        },
        {
          name: 'bios',
          description: 'BIOS management',
        },
        {
          name: 'systems',
          description: 'Emulation systems management',
        },
        {
          name: 'configuration',
          description: 'Global and system configuration',
        },
        {
          name: 'media',
          description: 'Media (screenshots, videos) management',
        },
        {
          name: 'roms',
          description: 'ROMs management',
        },
        {
          name: 'metadata',
          description: 'ROMs metadata',
        },
        {
          name: 'status',
          description: 'Current system/game state',
        },
        {
          name: 'themes',
          description: 'Interface themes management',
        },
      ],
      paths,
    };
  } catch (error) {
    console.error('Failed to fetch routes from backend:', error);
    // Fallback to empty paths if backend is not available
    return {
      openapi: '3.0.0',
      info: {
        title: 'Recalbox API',
        description: 'API for Recalbox management',
        version: '1.0.0',
      },
      servers: [
        {
          url: process.env.API_URL?.replace('/api', ''),
          description: 'Local Recalbox server',
        },
      ],
      tags: [
        {
          name: 'versions',
          description: 'Version information',
        },
        {
          name: 'architecture',
          description: 'System architecture information',
        },
        {
          name: 'monitoring',
          description: 'System monitoring and storage',
        },
        {
          name: 'bios',
          description: 'BIOS management',
        },
        {
          name: 'systems',
          description: 'Emulation systems management',
        },
        {
          name: 'configuration',
          description: 'Global and system configuration',
        },
        {
          name: 'media',
          description: 'Media (screenshots, videos) management',
        },
        {
          name: 'roms',
          description: 'ROMs management',
        },
        {
          name: 'metadata',
          description: 'ROMs metadata',
        },
        {
          name: 'status',
          description: 'Current system/game state',
        },
        {
          name: 'themes',
          description: 'Interface themes management',
        },
      ],
      paths: {},
    };
  }
}
