//
// Created by bkg2k on 13/10/23.
//
#pragma once

#include "components/base/Component.h"
#include <utils/String.h>
#include <memory>
#include "resources/TextureResource.h"
#include "rendering/textures/Texture.h"
#include <components/base/ThemableComponent.h>

class PictureComponent : public ThemableComponent
{
  public:
    PictureComponent(WindowManager&window, bool keepRatio, const Path& imagePath, bool forceLoad);
    PictureComponent(WindowManager&window, bool forceLoad)
      : PictureComponent(window, false, Path::Empty, forceLoad)
    {
    }
    explicit PictureComponent(WindowManager& window, bool keepRatio, const Path& imagePath)
      : PictureComponent(window, keepRatio, imagePath, false)
    {
    }
    explicit PictureComponent(WindowManager& window)
      : PictureComponent(window, false, Path::Empty, false)
    {
    }

    ~PictureComponent() override = default;

    //! Set size in function of parent size
    void setNormalisedSize(float width, float height)
    {
      Vector2f pos = denormalise(width, height);
      setSize(pos.x(), pos.y());
    }

    //Loads the image at the given filepath. Will tile if tile is true (retrieves texture as tiling, creates vertices accordingly).
    void setImage(const Path& path, bool tile = false);
    [[nodiscard]] Path getImage() const { return mPath; };

    //! Remove image
    void ClearImage() { setImage(Path::Empty); }

    void setOpacity(unsigned char opacity) override;

    // Resize the image to be as large as possible but fit within a box of this size.
    // Can be set before or after an image is loaded.
    // Never breaks the aspect ratio. setMaxSize() and setResize() are mutually exclusive.
    void setKeepRatio(bool keepRatio) { mKeepRatio = keepRatio; }

    void setColor(unsigned int color) override;

    void Render(const Transform4x4f& parentTrans) override;

    /*!
     * @brief Set component visibility
     * @param enabled True (default) to render the component, false to hide it
     */
    void SetVisible(bool visible) { mVisible = visible; }

    /*!
     * @brief Set component visibility
     * @param enabled True (default) to render the component, false to hide it
     */
    [[nodiscard]] bool Visible() const { return mVisible; }

    /*!
     * @brief Apply theme element to this image
     * @param element Theme element
     * @param properties Properties to set
     */
    void OnApplyThemeElement(const ThemeElement& element, ThemePropertyCategory properties) override;

    /*!
     * @brief Return theme element type
     * @return Element type
     */
    [[nodiscard]] ThemeElementType GetThemeElementType() const override { return ThemeElementType::Image; }

  private:
    Path mPath;
    Texture mTexture;
    unsigned int mColorShift;
    unsigned char mFadeOpacity;
    bool mFading;
    bool mForceLoad;
    bool mVisible;
    bool mKeepRatio;
    bool mTiled;

    bool fadeIn(bool textureLoaded);
};

