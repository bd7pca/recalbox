//
// Created by bkg2k on 14/01/2020.
//
#pragma once

#include "TextureHolder.h"
#include "rendering/opengl/Vertex.h"

class TextureManager;

class Texture
{
  private:
    //! TextureHolder reference - Cannot be null.
    TextureHolder* mTexture;

    /*!
     * @brief Original constructor - Only accessible from TextureManager
     * @param textureHolder Texture holder reference
     */
    explicit Texture(TextureHolder* textureHolder)
      : mTexture(textureHolder)
    {
      mTexture->IncReference();
    }

    friend TextureManager;

  public:
    /*!
     * @brief Default constructor
     */
    Texture()
      : mTexture(nullptr)
    {
    }

    /*!
     * @brief Destructor - Delete original Texture holder when reference count reached 0
     */
    ~Texture()
    {
      if (mTexture != nullptr)
        if (mTexture->DecReference() == 0)
          delete mTexture;
    }

    /*!
     * @brief Copy constructor - Increase reference count
     * @param source source object
     */
    Texture(const Texture& source)
      : Texture(source.mTexture)
    {
    }

    /*!
     * @brief Move constructor - Reference count does not move
     * @param source source object
     */
    Texture(Texture&& source) noexcept
      : mTexture(source.mTexture)
    {
      source.mTexture = nullptr;
    }

    /*!
     * @brief Copy operator - Increase reference if not self-copied
     * @param source source object
     * @return this
     */
    Texture& operator = (const Texture& source)
    {
      if (&source != this)
      {
        // Remove old reference
        if (mTexture != nullptr)
          if (mTexture->DecReference() == 0)
            delete mTexture;

        // Assign new reference
        mTexture = source.mTexture;
        mTexture->IncReference();
      }
      return *this;
    }

    /*!
     * @brief Move operator - Reference count does not move
     * @param source source object
     * @return this
     */
    Texture& operator = (Texture&& source) noexcept
    {
      if (&source != this)
      {
        // Remove old reference
        if (mTexture != nullptr)
          if (mTexture->DecReference() == 0)
            delete mTexture;

        // Assign new reference
        mTexture = source.mTexture;
        source.mTexture = nullptr;
      }

      return *this;
    }

    /*!
     * @brief Check if underlying object exists
     * @return True if the underlying object is not null
     */
    bool Valid() const
    {
      return (mTexture != nullptr);
    }

    /*
     * Protected Rooting
     */

    /*!
     * @brief Blit texture
     * @param vertex Vertex list
     * @param color Color list
     * @param vertexCount Vectex count
     * @param tiled Draw tiled texture
     */
    void Render(const Vertex vertex[], const GLubyte color[], int vertexCount, bool tiled);

    /*!
     * @brief Blit texture
     * @param vertex Vertex list
     * @param color Color list
     * @param vertexCount Vectex count
     * @param tiled Draw tiled texture
     */
    void Render(const Vertex vertex[], unsigned int color, int vertexCount, bool tiled);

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
     * @brief Get resource size
     * @return Size
     */
    Vector2i Size();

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
    void SetPath(const Path& path);

    /*!
     * @brief Check if the texture is ready to be drawn
     * @return True if the texture is loaded or loading
     */
    bool IsReady() const
    {
      if (mTexture != nullptr) return mTexture->Status() == TextureHolder::Status::Loaded;
      return false;
    }

    /*!
     * @brief Check if the texture is ready to be drawn. If not, request the load
     * @return True if the texture is loaded
     */
    bool MakeReady();

    /*!
     * @brief Clear the texture and free all
     */
    void Clear()
    {
      if (mTexture != nullptr)
        mTexture->Clear();
    }

    int Identifier()
    {
      if (mTexture != nullptr) return (int)mTexture->mGLTextureID;
      return 0;
    }

};
