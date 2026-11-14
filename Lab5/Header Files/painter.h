#pragma once

#include "framework.h"
#include "shapes.h"
#include "resource.h"
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

class PAINTER
{
    private:
        int startX = 0;
        int startY = 0;

        LINE protoLine;
        RECTANGLE protoRectangle;
        DOT protoDot;
        ELLIPSE protoEllipse;
        LINE_OO protoLine_OO;
        CUBE protoCube;

        SHAPE* shape = nullptr;
        SHAPE* protoShape = &protoDot;

        bool isDrawing = false;

        std::vector<SHAPE*> shapes;
        
        PAINTER() = default;
    public:
        static PAINTER& GetInstance();
        ~PAINTER();

        void SetProtoShape(std::string type);
        void RemoveShapeByIndex(size_t index);
        
        const std::vector<SHAPE*>& GetShapes() const;

        void StartDrawing(HWND hWnd, int startX, int startY);
        void TempDrawing(HWND hWnd, int endX, int endY);
        void EndDrawing(HWND hWnd, int endX, int endY);

        bool SaveToCSV(const std::wstring& filePath) const;
        bool LoadFromCSV(const std::wstring& filePath);

        void DrawAll(HDC hdc) const;
};