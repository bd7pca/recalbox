//
// Created by bkg2k on 13/12/2020.
//
#pragma once

struct FontEffect
{
  private:
    //! Give font class direct access
    friend class NewFont;

    //! Final structure
    struct Final
    {
      float HorizontalScaling; //!< Horizontal scaling ratio
      float VerticalScaling;   //!< Vertical scaling ratio (in recpect of the vertical origin, baseline or any other)
      float Inclination;       //!< Top fond inclinaation ratio (ratio applied to the font max height to get pixel offset)
      bool Bold;               //!< If set, the font is drawn twice at X and X+1
    };

    //! Original structure
    struct
    {
      float HorizontalScaling; //!< Horizontal scaling ratio
      float VerticalScaling;   //!< Vertical scaling ratio (in recpect of the vertical origin, baseline or any other)
      float Inclination;       //!< Top fond inclinaation ratio (ratio applied to the font max height to get pixel offset)
      bool Italic;             //!< If set, provide an additional inclination of 25%
      bool Bold;               //!< If set, the font is drawn twice at X and X+1
    }
    Original; //! Original values as set by the caller

    //! Finalize computations
    Final Finalize() const
    {
      Final f { Original.HorizontalScaling, Original.VerticalScaling, Original.Inclination, Original.Bold };
      if (Original.Italic) f.Inclination += 0.25f;
      return f;
    }

  public:
    //! Default constructor - no effect
    FontEffect()
      : Original{ 1.0f, 1.0f, 0.0f, false, false }
    {
    }

    void Reset()
    {
      Original = { 1.0f, 1.0f, 0.0f, false, false };
    }

    //! Set Italic
    FontEffect& SetItalic(bool on)
    {
      Original.Italic = on;
      return *this;
    }

    //! Set Bold
    FontEffect& SetBold(bool on)
    {
      Original.Bold = on;
      return *this;
    }

    //! Set inclination
    FontEffect& SetInclination(float inclination)
    {
      Original.Inclination = inclination;
      return *this;
    }

    //! Set scaling
    FontEffect& SetScaling(float horizontal, float vertical)
    {
      Original.HorizontalScaling = horizontal;
      Original.VerticalScaling = vertical;
      return *this;
    }

    //! Set scaling
    FontEffect& SetHScaling(float horizontal)
    {
      Original.HorizontalScaling = horizontal;
      return *this;
    }

    //! Set scaling
    FontEffect& SetVScaling(float vertical)
    {
      Original.VerticalScaling = vertical;
      return *this;
    }
};
