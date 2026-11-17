#include "shapes.h"

void SHAPE::Set(int x1, int y1, int x2, int y2)
{
    this->x1 = x1;
    this->y1 = y1;
    this->x2 = x2;
    this->y2 = y2;
}

int SHAPE::GetX1() const { return x1; }
int SHAPE::GetX2() const { return x2; }
int SHAPE::GetY1() const { return y1; }
int SHAPE::GetY2() const { return y2; }

bool SHAPE::IsSelected() const { return isSelected; }

void SHAPE::SetIsSelected(bool isSelected)
{
    this->isSelected = isSelected;
}



// LINE

const std::string LINE::GetName() const { return "line"; }
const wchar_t* LINE::WGetName() const { return L"line"; }


void LINE::Show(HDC hdc, HPEN hPen) const
{
    Show(hdc, hPen, x1, y1, x2, y2);
}

void LINE::Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2) const
{
    HPEN oldPen = (HPEN)SelectObject(hdc, hPen);
    int oldBkMode = SetBkMode(hdc, TRANSPARENT);

    MoveToEx(hdc, x1, y1, NULL);
    LineTo(hdc, x2, y2);

    SelectObject(hdc, oldPen);
    SetBkMode(hdc, oldBkMode);
}


SHAPE* LINE::Clone() const
{
    return new LINE(*this);
}

//DOT

void DOT::Show(HDC hdc, HPEN hPen) const
{
    SetPixel(hdc, x1, y1, RGB(0, 0, 0));
}


const std::string DOT::GetName() const { return "dot"; }
const wchar_t* DOT::WGetName() const { return L"dot"; }

SHAPE* DOT::Clone() const
{
    return new DOT(*this);
}



//RECTANGLE


void RECTANGLE::Show(HDC hdc, HPEN hPen) const
{
    HBRUSH orangeBrush = CreateSolidBrush(RGB(255, 128, 0));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, orangeBrush); 

    Show(hdc, hPen, x1, y1, x2, y2, orangeBrush);

    SelectObject(hdc, oldBrush);
    DeleteObject(orangeBrush);
}

void RECTANGLE::Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2, HBRUSH hBrush) const
{
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, hBrush);
    HPEN oldPen = (HPEN)SelectObject(hdc, hPen);
    
    Rectangle(hdc, x1, y1, x2, y2);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
}

const std::string RECTANGLE::GetName() const { return "rectangle"; }
const wchar_t* RECTANGLE::WGetName() const { return L"rectangle"; }

SHAPE* RECTANGLE::Clone() const
{
    return new RECTANGLE(*this);
}


//ELLIPSE


void ELLIPSE::Show(HDC hdc, HPEN hPen) const
{
    Show(hdc, hPen, x1, y1, x2, y2);
}

void ELLIPSE::Show(HDC hdc, HPEN hPen, int x1, int y1, int x2, int y2) const
{
    HPEN oldPen = (HPEN)SelectObject(hdc, hPen);

    const int dx = abs(x1 - x2);
    const int dy = abs(y1 - y2);

    Ellipse(hdc, x1 - dx, y1 - dy, x1 + dx, y1 + dy);

    SelectObject(hdc, oldPen);
}

const std::string ELLIPSE::GetName() const { return "ellipse"; }
const wchar_t* ELLIPSE::WGetName() const { return L"ellipse"; }

SHAPE* ELLIPSE::Clone() const
{
    return new ELLIPSE(*this);
}


//LINE_OO


SHAPE* LINE_OO::Clone() const
{
    return new LINE_OO(*this);
}

void LINE_OO::Show(HDC hdc, HPEN hPen) const
{
    LINE::Show(hdc, hPen);

    const int radius = 6;

    ELLIPSE::Show(hdc, hPen, x1, y1, x1 + radius, y1 + radius);
    ELLIPSE::Show(hdc, hPen, x2, y2, x2 + radius, y2 + radius);
}

const std::string LINE_OO::GetName() const { return "line_oo"; }
const wchar_t* LINE_OO::WGetName() const { return L"line_oo"; }



//CUBE


SHAPE* CUBE::Clone() const
{
    return new CUBE(*this);
}

void CUBE::Show(HDC hdc, HPEN hPen) const
{
    const int dx = (x2 - x1) / 3;
    const int dy = (y2 - y1) / 3;
    HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
    RECTANGLE::Show(hdc, hPen, x1 + dx, y1, x2, y2 - dy, nullBrush);

    RECTANGLE::Show(hdc, hPen, x1, y1 + dy, x2 - dx, y2, nullBrush);

    LINE::Show(hdc, hPen, x1, y1 + dy, x1 + dx, y1);
    LINE::Show(hdc, hPen, x2 - dx, y1 + dy, x2, y1);
    LINE::Show(hdc, hPen, x1, y2, x1 + dx, y2 - dy);
    LINE::Show(hdc, hPen, x2 - dx, y2, x2, y2 - dy);

}

const std::string CUBE::GetName() const { return "cube"; }
const wchar_t* CUBE::WGetName() const { return L"cube"; }

