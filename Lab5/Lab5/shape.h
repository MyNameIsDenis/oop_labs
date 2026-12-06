#pragma once
#include <windows.h>

// Абстрактний базовий клас геометричної форми.
// Похідні класи успадковують його віртуально, щоб у множинному
// успадкуванні (LineOOShape, CubeShape) був лише один набір координат.
class Shape
{
protected:
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
    bool track = false;     // режим "гумового" сліду

    // Перо та пензель з урахуванням режиму сліду
    HPEN CreateShapePen(COLORREF color) const;
    HGDIOBJ ShapeBrush(HBRUSH fill) const;
public:
    virtual ~Shape() {}
    void Set(long x1, long y1, long x2, long y2);
    // Координати за точкою натискання (x0, y0) і поточною точкою (x, y)
    virtual void SetFromDrag(long x0, long y0, long x, long y) { Set(x0, y0, x, y); }
    virtual void Show(HDC hdc) = 0;
    void ShowTrack(HDC hdc);
    virtual Shape* Clone() const = 0;
    virtual const wchar_t* Name() const = 0;   // назва для користувача
    virtual const char* Key() const = 0;       // ідентифікатор типу у файлі
    void GetCoords(long& x1, long& y1, long& x2, long& y2) const;
};

// Фабрика форм за ідентифікатором типу (потрібна для читання файлу).
// Кожен клас реєструє себе сам, тому новий тип не вимагає змін фабрики.
class ShapeFactory
{
public:
    typedef Shape* (*Creator)();
    static void Register(const char* key, Creator creator);
    static Shape* Create(const char* key);
};

template <class T>
struct ShapeRegistrar
{
    explicit ShapeRegistrar(const char* key) { ShapeFactory::Register(key, [] () -> Shape* { return new T; }); }
};

class PointShape : public virtual Shape
{
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new PointShape; }
    const char* Key() const override { return "Point"; }
    const wchar_t* Name() const override { return L"Крапка"; }
};

class LineShape : public virtual Shape
{
protected:
    COLORREF lineColor = RGB(0, 0, 0);
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new LineShape; }
    const char* Key() const override { return "Line"; }
    const wchar_t* Name() const override { return L"Лінія"; }
};

// Ж mod 2 = 1: увід від центру до кута; Ж mod 5 = 0: чорний контур, біле заповнення
class RectShape : public virtual Shape
{
protected:
    COLORREF rectColor = RGB(0, 0, 0);
    bool rectFilled = true;
    COLORREF rectFill = RGB(255, 255, 255);
public:
    void SetFromDrag(long x0, long y0, long x, long y) override;
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new RectShape; }
    const char* Key() const override { return "Rect"; }
    const wchar_t* Name() const override { return L"Прямокутник"; }
};

// Ж mod 2 = 1: увід по двох кутах; Ж mod 5 = 0: чорний контур без заповнення
class EllipseShape : public virtual Shape
{
protected:
    COLORREF ellipseColor = RGB(0, 0, 0);
    bool ellipseFilled = false;
    COLORREF ellipseFill = RGB(255, 255, 255);
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new EllipseShape; }
    const char* Key() const override { return "Ellipse"; }
    const wchar_t* Name() const override { return L"Еліпс"; }
};
