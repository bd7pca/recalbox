#pragma once

#include <utils/os/system/Mutex.h>
#include <components/base/Component.h>
#include <components/ComponentGrid.h>
#include <components/NinePatchComponent.h>
#include <components/TextComponent.h>

class AnimatedImageComponent;

class BusyComponent : public Component
{
  public:
    explicit BusyComponent(WindowManager&window);
    ~BusyComponent() override = default;

    void onSizeChanged() override;
    String getText();

    void Render(const Transform4x4f& parentTrans) override;

    [[nodiscard]] float RealWidth() const { return mBackground.getSize().x(); }
    [[nodiscard]] float RealHeight() const { return mBackground.getSize().y(); }

    void Enable(bool enable) { mEnabled = enable; }

    void SetFont(std::shared_ptr<Font> font)
    {
      mText->setFont(font);
      onSizeChanged();
    }

    /*!
     * @brief Set main text
     * @param txt Text to set
     */
    void SetText(const String& txt, bool keepHighestWidth = false);
    void SetSecondaryText(const String& txt);

  private:
    NinePatchComponent mBackground;
    ComponentGrid mGrid;

    std::shared_ptr<AnimatedImageComponent> mAnimation;
    std::shared_ptr<TextComponent> mText;
    std::shared_ptr<TextComponent> mSubText;

    Mutex mMutex;
    String mThreadMessage;
    String mThreadMessage2;
    float mHighestWidth;
    bool mThreadMessagechanged;
    bool mEnabled;
    bool mKeepHighestWidth;
};