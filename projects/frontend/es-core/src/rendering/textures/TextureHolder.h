//
// Created by Bkg2k on 10/01/2020.
//
#pragma once

#include <platform_gl.h>

#include "utils/datetime/DateTime.h"
#include "utils/os/fs/Path.h"
#include "utils/os/system/Mutex.h"
#include <utils/math/Vector2i.h>
#include "utils/cplusplus/Bitflags.h"
#include "utils/cplusplus/INoCopy.h"
#include "IUnloadable.h"
#include "utils/storage/Array.h"
#include "rendering/opengl/Vertex.h"
#include "rendering/images/IImage.h"
#include "rendering/images/vectors/Svg.h"
#include "rendering/images/pixels/Png.h"

class TextureHolder : private INoCopy, public IUnloadable
{
  public:
    //! Texture properties ad a bitflag
    enum class Properties
    {
      None          =  0, //!< No properties
      ImmediateLoad =  1, //!< Require to be loaded immediately (no threaded-load)
      NoCache       =  2, //!< Texture must not be cached
      Mutable       =  4, //!< Texture is a mutable texture, must not be cached
      Free          =  8, //!< Free texture, not loaded from file, created once, always available
      Alpha         = 16, //!< Alpha only texture (non ARGB). Only active when used with Free
      NoFiltering   = 32, //!< Do not use bilinear filtering. Use nearest instead
    };

    //! Load status
    enum class Status
    {
      Unloaded, //!< Texture is not loaded yet or has been unloaded
      Loading,  //!< Texture is currently loading
      Loaded,   //!< Texture is loaded
    };

    static inline unsigned long long Tick()
    {
      timespec time = { 0, 0 };
      clock_gettime(CLOCK_REALTIME, &time);
      return ((long long)time.tv_sec << 24) | (time.tv_nsec >> 8);
    }

    /*!
     * @brief Build a new texture
     * @param path File to load
     * @param properties Texture properties
     */
    explicit TextureHolder(const Path& path, Properties properties = Properties::None);

    /*!
     * @brief Build a new texture
     * @param path File to load
     * @param targetWidth target width (for SVG only)
     * @param targetWidth target height (for SVG only)
     * @param properties Texture properties
     */
    explicit TextureHolder(const Path& path, int targetWidth, int targetHeight, Properties properties = Properties::None);

    /*!
     * @brief Destructor
     */
    virtual ~TextureHolder();

    /*!
     * @brief Special method for fast texture update (video player)
     * @param data RGBA data
     * @param width Data (and texture) width
     * @param height Data (and texture) height
     * @return True
     */
    bool UpdateFromRawData(const unsigned char* data, int width, int height);

    //! Clear texture data and reset size
    void Clear() { Unload(); }

    /*!
     * @brief Upload an alpha bitmap into the texture
     * @param width Bitmap width
     * @param height Bitmap Height
     * @param data Pointer to Bitmap data, one byte per pixel
     */
    void UploadAlpha(int width, int height, const void* data);

    /*!
     * @brief Upload an RGBA bitmap into the texture
     * @param width Bitmap width
     * @param height Bitmap Height
     * @param data Pointer to Bitmap data, 4 byte per pixel
     */
    void UploadRGBA(int width, int height, const void* data);

    /*!
     * @brief Upload an alpha bitmap into the texture
     * @param x Destination x coordinate (in pixel)
     * @param y Destination y coordinate (in pixel)
     * @param width Bitmap width
     * @param height Bitmap Height
     * @param data Pointer to Bitmap data, one byte per pixel
     */
    void UploadAlphaPart(int x, int y, int width, int height, const void* data);

    /*!
     * @brief Upload an RGBA bitmap into the texture
     * @param x Destination x coordinate (in pixel)
     * @param y Destination y coordinate (in pixel)
     * @param width Bitmap width
     * @param height Bitmap Height
     * @param data Pointer to Bitmap data, 4 byte per pixel
     */
    void UploadRGBAPart(int x, int y, int width, int height, const void* data);

    /*!
     * @brief Blit part of the texture
     * @param vertex Vertex list
     * @param color Color list
     * @param vertexCount Vectex count
     * @param tiled Draw tiled texture
     */
    void Render(const Vertex vertex[], const GLubyte color[], int vertexCount, bool tiled);

    /*!
     * @brief Blit part of the texture
     * @param vertex Vertex list
     * @param color Color list
     * @param vertexCount Vectex count
     * @param tiled Draw tiled texture
     */
    void Render(const Vertex vertex[], unsigned int color, int vertexCount, bool tiled);

    //! Get last use timestamp
    unsigned long long LastUse() const { return mLastUse; }

    //! Check if the current texture has to be loaded immediately
    bool MustLoadImmediately() const { return ((int)mProperties & (int)Properties::ImmediateLoad) != 0; }

    //! Check if the texture is mutable
    bool IsMutable() const { return ((int)mProperties & (int)Properties::Mutable) != 0; }

    //! Check if the texture is mutable
    bool IsFree() const { return ((int)mProperties & (int)Properties::Free) != 0; }

    //! Check if the texture is built from an SVG file
    bool IsSVG() const { return mIsSVG; }

    //! Get current status
    enum Status Status() const { return mStatus; }

    //! Check if the target size has been set
    bool HasTargetSize() const { return (mTargetWidth | mTargetHeight) != 0; }

    //! Return the texture as a IUnloadable object
    IUnloadable& AsIUnloadable() { return *((IUnloadable*)this); }

    /*!
     * @brief Get resource size
     * @return Size
     */
    Vector2i Size();

    /*!
     * @brief Free all possible CPU caches of this object
     */
    void FreeCPUCaches() { mImage.ClearCaches(); }

    /*!
     * @brief Get file path
     * @return File path (may be empty)
     */
    const Path& FilePath() { return mImage.FilePath(); }

    /*
     * Free texture only
     */

    /*!
     * @brief Set target size (SVG only, FreeTexture only)
     * @param width Required width
     * @param height Required height
     * @note If the texture is already loaded, it is unloaded
     */
    void SetTargetSize(int width, int height);

    /*!
     * @brief Set file path
     * @param path new file path
     * @note If the texture is already loaded, it is unloaded
     */
    //void SetPath(const Path& path);

    /*
     * Statistics
     */

    /*!
     * @brief Return consummed CPU by this object
     * @return Byte consummed
     */
    int CPUConsummed() const { return mImage.CacheSize(); }

    /*!
     * @brief Return estimated consummed GPU by this object
     * @return Byte consummed
     */
    int GPUConsummed() const { return mGLTextureID != 0 ? mWidth * mHeight * 4 : 0; }

  protected:
    //! Resource path
    IImage& mImage;

    //! Texture loading/unloading protection
    Mutex mMutex;

    //! Last use timestamp
    unsigned long long mLastUse;

    //! Reference counter
    int mReferenceCount;

    //! GL Texture id
    GLuint mGLTextureID;

    //! Texture width
    int mWidth;
    //! Texture height
    int mHeight;
    //! Target width (SVG)
    int mTargetWidth;
    //! Target height (SVG)
    int mTargetHeight;

    //! Properties
    Properties mProperties;

    //! Status
    enum Status mStatus;

    //! SVG?
    bool mIsSVG;

    /*!
     * @brief Create and upload content to a GL texture
     * @return Error code
     */
    RenderingError Prepare();

    /*!
     * @brief Set last use to now
     */
    void Touch()
    {
      mLastUse = Tick();
    }

    /*!
     * @brief Load texture from SVG/PNG file and resize to mTargetWidth/mTargetHeight
     * @return Error code
     */
    RenderingError LoadContent();

    //! Increase references
    void IncReference() { ++mReferenceCount; }

    //! Decrease references
    int DecReference() { return --mReferenceCount; }

    /*
     * IUnloadable implementation
     */

    //! Load texture content
    RenderingError Load() final;

    //! Unload texture content
    void Unload() final;

    //! Unload CPU caches
    void UnloadCaches() final;

    /*!
     * @brief Load a PNG file from the given bugger and return raw image
     * @param data Source PNG data
     * @param width Width of the image (output)
     * @param height Height of the image (ouput)
     * @return Raw image data
     */
    static ByteArray DecodeImage(const ByteArray& data, int& width, int& height);

    //! Identify SVG file
    static bool IdentifySVG(const Path& path) { return path.Extension().ToLowerCase() == ".svg"; }

    //! Create image manager regarding file type
    static IImage* CreateImage(const Path& path) { return IdentifySVG(path) ? ((IImage*)new Svg(path)) : ((IImage*)new Png(path)); }

    friend class Texture;
};

DEFINE_BITFLAG_ENUM(TextureHolder::Properties, int)
