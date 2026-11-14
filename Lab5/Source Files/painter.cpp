#include "painter.h"

#include <memory>

PAINTER& PAINTER::GetInstance()
{
    static PAINTER instance;
    return instance;
}

PAINTER::~PAINTER()
{
    if (shape != nullptr)
    {
        delete shape;
        shape = nullptr;
    }

    for (SHAPE* s : shapes)
    {
        delete s;
    }
    shapes.clear();
}

void PAINTER::RemoveShapeByIndex(size_t index)
{
    if (index < shapes.size())
    {
        delete shapes[index];
        shapes.erase(shapes.begin() + index);
    }
}

const std::vector<SHAPE*>& PAINTER::GetShapes() const
{
    return shapes;
}

void PAINTER::SetProtoShape(std::string type)
{
    if(type == "dot") protoShape = &protoDot;
    if(type == "line") protoShape = &protoLine;
    if(type == "rectangle") protoShape = &protoRectangle;
    if(type == "ellipse") protoShape = &protoEllipse;
    if(type == "line_oo") protoShape = &protoLine_OO;
    if(type == "cube") protoShape = &protoCube;   
}

void PAINTER::StartDrawing(HWND hWnd, int startX, int startY)
{
    this->startX = startX;
    this->startY = startY;

    if (shape != nullptr)
    {
        delete shape;
    }

    shape = protoShape->Clone();
    shape->Set(startX, startY, startX, startY);

    isDrawing = true;
}

void PAINTER::TempDrawing(HWND hWnd, int endX, int endY)
{
    if (isDrawing && shape != nullptr)
    {
        shape->Set(startX, startY, endX, endY);

        InvalidateRect(hWnd, NULL, FALSE);
    }
}

void PAINTER::EndDrawing(HWND hWnd, int endX, int endY)
{
    if (isDrawing && shape != nullptr)
    {
        if (shapes.size() < MAX_SHAPES)
        {
            shape->Set(startX, startY, endX, endY);

            shapes.push_back(shape);
            shape = nullptr;
        }

        else 
        {
            delete shape;
            shape = nullptr;
        }

        isDrawing = false;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

void PAINTER::DrawAll(HDC hdc) const
{
    HPEN defPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN dashPen = CreatePen(PS_DASH, 1, RGB(0, 0, 0));
    HPEN bluePen = CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
    
    for (size_t i = 0; i < shapes.size(); ++i)
    {
        if (shapes[i] != nullptr)
        {
            bool isSelected = shapes[i]->IsSelected();
            if(isSelected) 
            {
                shapes[i]->Show(hdc, bluePen);
            }
            else 
            {
                shapes[i]->Show(hdc, defPen);
            }
        }
    }

    if (isDrawing && shape != nullptr)
    {
        shape->Show(hdc, dashPen);
    }

    DeleteObject(dashPen);  
    DeleteObject(defPen);
}

static std::string WideToUtf8(const std::wstring& wstr)
{
    if (wstr.empty()) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, wstr.data(), (int)wstr.size(), nullptr, 0, nullptr, nullptr);
    if (size <= 0) return {};
    std::string result(size, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.data(), (int)wstr.size(), &result[0], size, nullptr, nullptr);
    return result;
}

bool PAINTER::SaveToCSV(const std::wstring& filePath) const
{
    std::ofstream file(std::filesystem::path(filePath), std::ios::out | std::ios::binary);
    if (!file.is_open()) return false;

    file << "ID;Type;X1;Y1;X2;Y2\r\n";

    for (size_t i = 0; i < shapes.size(); ++i)
    {
        if (shapes[i] != nullptr)
        {
            file << (i + 1) << ';' << WideToUtf8(shapes[i]->ToCSV()) << "\r\n";
        }
    }

    return true;
}

bool PAINTER::LoadFromCSV(const std::wstring& filePath)
{
    std::ifstream file(std::filesystem::path(filePath), std::ios::in | std::ios::binary);

    if (!file.is_open()) return false;

    std::string line;

    if (!std::getline(file, line)) return false;

    if (!line.empty() && line.back() == '\r') line.pop_back();

    if (line != "ID;Type;X1;Y1;X2;Y2") return false;

    std::vector<SHAPE*> loadedShapes;

    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line.empty()) continue;

        std::istringstream row(line);
        std::string fields[6];

        for (int i = 0; i < 6; ++i)
        {
            if (!std::getline(row, fields[i], ';')) return false;
        }

        int id, x1, y1, x2, y2;

        auto parseInt = [](const std::string& text, int& value)
        {
            try
            {
                size_t pos;
                value = std::stoi(text, &pos);
                return pos == text.size();
            }
            catch (const std::exception&)
            {
                return false;
            }
        };

        if (
            !parseInt(fields[0], id) || id <= 0 ||
            !parseInt(fields[2], x1) ||
            !parseInt(fields[3], y1) ||
            !parseInt(fields[4], x2) ||
            !parseInt(fields[5], y2))
        {
            return false;
        }

        SHAPE* newShape = nullptr;
        const std::string& type = fields[1];

        if (type == "dot") newShape = new DOT;
        else if (type == "line") newShape = new LINE;
        else if (type == "rectangle") newShape = new RECTANGLE;
        else if (type == "ellipse") newShape = new ELLIPSE;
        else if (type == "line_oo") newShape = new LINE_OO;
        else if (type == "cube") newShape = new CUBE;
        else return false;

        newShape->Set(x1, y1, x2, y2);
        loadedShapes.push_back(newShape);

        if (loadedShapes.size() > MAX_SHAPES) return false;
    }

    if (file.bad()) return false;

    std::vector<SHAPE*> newShapes;

    for (const auto& loaded : loadedShapes) newShapes.push_back(loaded);
    
    for (SHAPE* oldShape : shapes) delete oldShape;

    shapes.clear();
    shapes.swap(newShapes);

    delete shape;
    shape = nullptr;
    isDrawing = false;

    return true;
}