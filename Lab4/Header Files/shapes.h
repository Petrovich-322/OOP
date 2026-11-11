#pragma once
#include "framework.h"

class SHAPE
{
    protected: 
        int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    public:
        void Set(int x1, int y1, int x2, int y2);

        SHAPE() {}
        virtual ~SHAPE() = default;
        virtual SHAPE* Clone() const = 0;
        virtual void Show(HDC hdc, HPEN hPen) const = 0;
};

class LINE: virtual public SHAPE
{
    protected:
        void Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2) const;
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;
};

class DOT: public SHAPE
{
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;
};

class RECTANGLE: virtual public SHAPE
{    
    protected:
        void Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2, HBRUSH hBrush) const;
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;
};

class ELLIPSE: virtual public SHAPE
{
    protected:
        void Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2) const;
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;
};

class LINE_OO: public LINE, public ELLIPSE
{
    public:
        void Show(HDC hdc, HPEN hPen) const override;
  
        SHAPE* Clone() const override;
};

class CUBE: public RECTANGLE, public LINE
{
    public:
        void Show(HDC hdc, HPEN hPen) const override;
  
        SHAPE* Clone() const override;
};