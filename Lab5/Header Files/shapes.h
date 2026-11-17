#pragma once
#include "framework.h"

class SHAPE
{
    protected: 
        int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
        bool isSelected = false;
    public:
        void Set(int x1, int y1, int x2, int y2);

        int GetX1() const;
        int GetY1() const;
        int GetX2() const;
        int GetY2() const;

        SHAPE() {}
        virtual ~SHAPE() = default;
        bool IsSelected() const;
        void SetIsSelected(bool isSelected);
        virtual SHAPE* Clone() const = 0;
        virtual const std::string GetName() const = 0;
        virtual const wchar_t* WGetName() const = 0;
        virtual void Show(HDC hdc, HPEN hPen) const = 0;

        std::string ToCSV() const
        {
            return GetName() + ";" +
                std::to_string(x1) + ";" +
                std::to_string(y1) + ";" +
                std::to_string(x2) + ";" +
                std::to_string(y2);
        }
};

class LINE: virtual public SHAPE
{
    protected:
        void Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2) const;
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;

        const std::string GetName() const override;
        const wchar_t* WGetName() const override;
};

class DOT: public SHAPE
{
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;

        const std::string GetName() const override;
        const wchar_t* WGetName() const override;
};

class RECTANGLE: virtual public SHAPE
{
    protected:
        void Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2, HBRUSH hBrush) const;
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;

        const std::string GetName() const override;
        const wchar_t* WGetName() const override;
};

class ELLIPSE: virtual public SHAPE
{
    protected:
        void Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2) const;
    public:
        void Show(HDC hdc, HPEN hPen) const override;

        SHAPE* Clone() const override;

        const std::string GetName() const override;
        const wchar_t* WGetName() const override;
};

class LINE_OO: public LINE, public ELLIPSE
{
    public:
        void Show(HDC hdc, HPEN hPen) const override;
  
        SHAPE* Clone() const override;

        const std::string GetName() const override;
        const wchar_t* WGetName() const override;
};

class CUBE: public RECTANGLE, public LINE
{
    public:
        void Show(HDC hdc, HPEN hPen) const override;
  
        SHAPE* Clone() const override;

        const std::string GetName() const override;
        const wchar_t* WGetName() const override;
};