#include "SimpleGraphics.h"
#include <iostream>

using namespace std;

const int MAX_NUM_OF_SHAPES = 20;

// ============================= Point =============================== //

class Point
{
    int x{};
    int y{};

public:
    Point(int xCor, int yCor): x(xCor), y(yCor) {}
    int getX()
    {
        return x;
    }
    int getY()
    {
        return y;
    }
};

// ============================ Circle ============================= //

// Composition -> To Point

class Circle
{
    Point center;
    int radius;

public:
    Circle(int xCor, int yCor, int circleRadius)
        :  radius(circleRadius), center(xCor, yCor) {}

    void draw()
    {
        drawCircle(center.getX(), center.getY(), radius);
    }
};

// ============================ Ellipse ============================= //

// Composition -> To Point

class Ellipse
{
    Point center;
    int xRadius;
    int yRadius;

public:
    Ellipse(int xCor, int yCor, int rX, int rY)
        :  xRadius(rX), yRadius(rY), center (xCor, yCor) {}

    void draw()
    {
        drawEllipse(center.getX(), center.getY(), yRadius, xRadius);

    }
};

// ============================ Rect ============================= //

// Composition -> To Point

class Rect
{
    Point ul;
    Point lr;

public:
    Rect(int xCor1, int yCor1, int xCor2, int yCor2)
        : ul(xCor1, yCor1), lr(xCor2, yCor2) {}

    void draw()
    {
        drawRect(ul.getX(), ul.getY(), lr.getX(), lr.getY());
    }
};

// ============================ Line ============================= //

// Composition -> To Point

class Line
{
    Point p1;
    Point p2;

public:
    Line(int xCor1, int yCor1, int xCor2, int yCor2)
        : p1(xCor1, yCor1), p2(xCor2, yCor2) {}

    void draw()
    {
        drawLine(p1.getX(), p1.getY(), p2.getX(), p2.getY());
    }
};

// ============================ Triangle ============================= //

// Composition -> To Point

class Triangle
{
    Point p1;
    Point p2;
    Point p3;

public:
    Triangle(int xCor1, int yCor1, int xCor2, int yCor2, int xCor3, int yCor3)
        : p1(xCor1, yCor1), p2(xCor2, yCor2), p3(xCor3, yCor3) {}

    void draw()
    {
        drawTriangle(p1.getX(), p1.getY(), p2.getX(), p2.getY(), p3.getX(), p3.getY());
    }
};

// ============================ Picture ============================= //

// Composition -> All Shapes

class Picture
{
    Circle* circles[MAX_NUM_OF_SHAPES];
    int cNum{0};
    Ellipse* ellipses[MAX_NUM_OF_SHAPES];
    int eNum{0};
    Rect* rects[MAX_NUM_OF_SHAPES];
    int rNum{0};
    Line* lines[MAX_NUM_OF_SHAPES];
    int lNum{0};
    Triangle* triangles[MAX_NUM_OF_SHAPES];
    int tNum{0};

public:
    Picture() = default;

    void addCircle(int x, int y, int r)
    {
        // Check if we have space
        if (cNum < MAX_NUM_OF_SHAPES)
        {
            // The Picture *owns* the new Circle
            circles[cNum] = new Circle(x, y, r);
            cNum++;
        }
        else
        {
            cout << "Picture is full of circles!" << endl;
        }
    }

    void addEllipse(int x, int y, int rX, int rY)
    {
        if (eNum < MAX_NUM_OF_SHAPES)
        {
            ellipses[eNum] = new Ellipse(x, y, rX, rY);
            eNum++;
        }
        else
        {
            cout << "Picture is full of ellipses!" << endl;
        }
    }

    void addRect(int x1, int y1, int x2, int y2)
    {
        if (rNum < MAX_NUM_OF_SHAPES)
        {
            rects[rNum] = new Rect(x1, y1, x2, y2);
            rNum++;
        }
        else
        {
            cout << "Picture is full of rectangles!" << endl;
        }
    }

    void addLine(int x1, int y1, int x2, int y2)
    {
        if (lNum < MAX_NUM_OF_SHAPES)
        {
            lines[lNum] = new Line(x1, y1, x2, y2);
            lNum++;
        }
        else
        {
            cout << "Picture is full of lines!" << endl;
        }
    }

    void addTriangle(int x1, int y1, int x2, int y2, int x3, int y3)
    {
        if (tNum < MAX_NUM_OF_SHAPES)
        {
            triangles[tNum] = new Triangle(x1, y1, x2, y2, x3, y3);
            tNum++;
        }
        else
        {
            cout << "Picture is full of triangles!" << endl;
        }
    }

    void paint()
    {
        for(int i = 0; i < cNum; i++) circles[i]->draw();
        for(int i = 0; i < eNum; i++) ellipses[i]->draw();
        for(int i = 0; i < rNum; i++) rects[i]->draw();
        for(int i = 0; i < lNum; i++) lines[i]->draw();
        for(int i = 0; i < tNum; i++) triangles[i]->draw();
    }


    // Copy Constructor
    Picture(const Picture& other)
    {
        this->cNum = other.cNum;
        this->eNum = other.eNum;
        this->rNum = other.rNum;
        this->lNum = other.lNum;
        this->tNum = other.tNum;

        for(int i=0; i < cNum; i++) circles[i] = new Circle(*other.circles[i]);
        for(int i=0; i < eNum; i++) ellipses[i] = new Ellipse(*other.ellipses[i]);
        for(int i=0; i < rNum; i++) rects[i] = new Rect(*other.rects[i]);
        for(int i=0; i < lNum; i++) lines[i] = new Line(*other.lines[i]);
        for(int i=0; i < tNum; i++) triangles[i] = new Triangle(*other.triangles[i]);

        cout << "Copy Constructor called!" << endl;
    }

    // Copy Assignment Operator
    Picture& operator=(const Picture& other)
    {
        // No Self Assignment
        if (this == &other) return *this;

        for(int i=0; i<cNum; i++) delete circles[i];
        for(int i=0; i<eNum; i++) delete ellipses[i];
        for(int i=0; i<rNum; i++) delete rects[i];
        for(int i=0; i<lNum; i++) delete lines[i];
        for(int i=0; i<tNum; i++) delete triangles[i];

        this->cNum = other.cNum;
        this->eNum = other.eNum;
        this->rNum = other.rNum;
        this->lNum = other.lNum;
        this->tNum = other.tNum;

        for(int i=0; i < cNum; i++) circles[i] = new Circle(*other.circles[i]);
        for(int i=0; i < eNum; i++) ellipses[i] = new Ellipse(*other.ellipses[i]);
        for(int i=0; i < rNum; i++) rects[i] = new Rect(*other.rects[i]);
        for(int i=0; i < lNum; i++) lines[i] = new Line(*other.lines[i]);
        for(int i=0; i < tNum; i++) triangles[i] = new Triangle(*other.triangles[i]);

        cout << "Copy Assignment Operator called!" << endl;
        return *this;
    }

    // Destructor
    ~Picture()
    {
        // Delete Individual Objects
        for(int i=0; i < cNum; i++) delete circles[i];
        for(int i=0; i < eNum; i++) delete ellipses[i];
        for(int i=0; i < rNum; i++) delete rects[i];
        for(int i=0; i < lNum; i++) delete lines[i];
        for(int i=0; i < tNum; i++) delete triangles[i];
    }
};


// ============================ Main ============================= //

int main()
{
    initScreen();   // initialize ASCII screen

    // Student Code Below

    Picture pic;

    pic.addCircle(50, 50, 20);
    pic.addCircle(100, 100, 30);
    pic.addRect(10, 10, 40, 40);

    int x, y, r;
    cout << "Enter a circle (x y r): ";
    cin >> x >> y >> r;
    pic.addCircle(x, y, r);

    pic.paint();

    // Show screen
    renderScreen();

    return 0;
}


