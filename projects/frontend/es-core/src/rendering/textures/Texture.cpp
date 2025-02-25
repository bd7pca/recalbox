//
// Created by bkg2k on 14/01/2020.
//

#include "Texture.h"
#include "TextureManager.h"

void Texture::UploadAlpha(int width, int height, const void* data)
{
  if (mTexture != nullptr) mTexture->UploadAlpha(width, height, data);
  else
  {
    LOG(LogError) << "Drawing into null texture!";
    assert(false);
  }
}

void Texture::UploadRGBA(int width, int height, const void* data)
{
  if (mTexture != nullptr) mTexture->UploadRGBA(width, height, data);
  else
  {
    LOG(LogError) << "Drawing into null texture!";
    assert(false);
  }
}

void Texture::UploadAlphaPart(int x, int y, int width, int height, const void* data)
{
  if (mTexture != nullptr) mTexture->UploadAlphaPart(x, y, width, height, data);
  else
  {
    LOG(LogError) << "Drawing into null texture!";
    assert(false);
  }
}

void Texture::UploadRGBAPart(int x, int y, int width, int height, const void* data)
{
  if (mTexture != nullptr) mTexture->UploadRGBAPart(x, y, width, height, data);
  else
  {
    LOG(LogError) << "Drawing into null texture!";
    assert(false);
  }
}

void Texture::Render(const Vertex vertex[], const GLubyte color[], int vertexCount, bool tiled)
{
  if (mTexture != nullptr)
  {
    bool ready = IsReady();
    // Lazy or immediate loading
    if (!ready) { TextureManager::Instance().RequestTextureLoading(*this); ready = IsReady(); }
    // Ready?
    if (ready) mTexture->Render(vertex, color, vertexCount, tiled);
  }
  else
  {
    LOG(LogError) << "Drawing null texture!";
    assert(false);
  }
}

void Texture::Render(const Vertex vertex[], unsigned int color, int vertexCount, bool tiled)
{
  if (mTexture != nullptr)
  {
    bool ready = IsReady();
    // Lazy or immediate loading
    if (!ready) { TextureManager::Instance().RequestTextureLoading(*this); ready = IsReady(); }
    // Ready?
    if (ready) mTexture->Render(vertex, color, vertexCount, tiled);
  }
  else
  {
    LOG(LogError) << "Drawing null texture!";
    assert(false);
  }
}

Vector2i Texture::Size()
{
  if (mTexture != nullptr)
  {
    bool ready = IsReady();
    // Lazy or immediate loading
    if (!ready) { TextureManager::Instance().RequestTextureLoading(*this); ready = IsReady(); }
    // Ready?
    if (ready) return mTexture->Size();
  }
  else
  {
    LOG(LogError) << "Size request of null texture!";
    assert(false);
  }
  return { 0, 0 };
}

void Texture::SetTargetSize(int width, int height)
{
  if (mTexture != nullptr) mTexture->SetTargetSize(width, height);
  else
  {
    LOG(LogError) << "Set target size of null texture!";
    assert(false);
  }
}

/*void Texture::SetPath(const Path& path)
{
  if (mTexture != nullptr) mTexture->SetPath(path);
  else
  {
    LOG(LogError) << "Set path of null texture!";
    assert(false);
  }
}*/

bool Texture::MakeReady()
{
  if (mTexture != nullptr)
  {
    if (mTexture->Status() == TextureHolder::Status::Loaded) return true;
    else // Lazy loading
      TextureManager::Instance().RequestTextureLoading(*this);
  }
  return false;
}
