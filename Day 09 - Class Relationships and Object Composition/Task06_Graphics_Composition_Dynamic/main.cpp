#include "SimpleGraphics.h"
#include <iostream>

using namespace std;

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
    Circle** circles;
    int cNum;
    Ellipse** ellipses;
    int eNum;
    Rect** rects;
    int rNum;
    Line** lines;
    int lNum;
    Triangle** triangles;
    int tNum;

public:
    Picture():  circles{nullptr}, rects{nullptr}, lines{nullptr}, triangles{nullptr}, ellipses{nullptr} {}

    void setCircles(int n, Circle** arr)
    {
        cNum = n;
        circles = arr;
    }
    void setEllipses(int n, Ellipse** arr)
    {
        eNum = n;
        ellipses = arr;
    }
    void setRect(int n, Rect** arr)
    {
        rNum = n;
        rects = arr;
    }
    void setLines(int n, Line** arr)
    {
        lNum = n;
        lines = arr;
    }
    void setTriangles(int n, Triangle** arr)
    {
        tNum = n;
        triangles = arr;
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

        this ->circles = new Circle*[cNum];
        this ->ellipses = new Ellipse*[eNum];
        this ->rects = new Rect*[rNum];
        this ->lines = new Line*[lNum];
        this ->triangles = new Triangle*[tNum];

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

        for(int i=0; i < cNum; i++) delete circles[i];
        delete[] circles;

        for(int i=0; i < eNum; i++) delete ellipses[i];
        delete[] ellipses;

        for(int i=0; i < rNum; i++) delete rects[i];
        delete[] rects;

        for(int i=0; i < lNum; i++) delete lines[i];
        delete[] lines;

        for(int i=0; i < tNum; i++) delete triangles[i];
        delete[] triangles;

        this->cNum = other.cNum;
        this->eNum = other.eNum;
        this->rNum = other.rNum;
        this->lNum = other.lNum;
        this->tNum = other.tNum;

        this ->circles = new Circle*[cNum];
        this ->ellipses = new Ellipse*[eNum];
        this ->rects = new Rect*[rNum];
        this ->lines = new Line*[lNum];
        this ->triangles = new Triangle*[tNum];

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
        for(int i=0; i < cNum; i++)
        {
            delete circles[i];
        }
        // Delete the Array of Pointers
        delete[] circles;

        for(int i=0; i < eNum; i++)
        {
            delete ellipses[i];
        }
        delete[] ellipses;

        for(int i=0; i < rNum; i++)
        {
            delete rects[i];
        }
        delete[] rects;


        for(int i=0; i < lNum; i++)
        {
            delete lines[i];
        }
        delete[] lines;

        for(int i=0; i < tNum; i++)
        {
            delete triangles[i];
        }
        delete[] triangles;
    }
};


// ============================ Main ============================= //

// ============================ Helper Functions ============================= //

/**
 * Asks the user for the number of circles and their details,
 * then creates and returns the dynamic array of Circle pointers.
 */
Circle** createCircles(int& num_circles)
{
    cout << "Please enter How Many Circles you want: ";
    cin >> num_circles;

    Circle** circleArray = new Circle*[num_circles];

    for (int i = 0; i < num_circles; i++)
    {
        int px, py, r;
        cout << "--- Circle " << i + 1 << " ---" << endl;
        cout << "Enter center -> x: ";
        cin >> px;
        cout << "Enter center -> y: ";
        cin >> py;
        cout << "Enter radius: ";
        cin >> r;
        circleArray[i] = new Circle(px, py, r);
    }
    return circleArray;
}

/**
 * Asks the user for the number of ellipses and their details,
 * then creates and returns the dynamic array of Ellipse pointers.
 */
Ellipse** createEllipses(int& num_ellipses)
{
    cout << "\nPlease enter How Many Ellipses you want: ";
    cin >> num_ellipses;

    Ellipse** ellipseArray = new Ellipse*[num_ellipses];

    for (int i = 0; i < num_ellipses; i++)
    {
        int px, py, rx, ry;
        cout << "--- Ellipse " << i + 1 << " ---" << endl;
        cout << "Enter center -> x: ";
        cin >> px;
        cout << "Enter center -> y: ";
        cin >> py;

        cout << "Enter x-radius: ";
        cin >> rx;
        cout << "Enter y-radius: ";
        cin >> ry;
        ellipseArray[i] = new Ellipse(px, py, rx, ry);
    }
    return ellipseArray;
}

/**
 * Asks the user for the number of rectangles and their details,
 * then creates and returns the dynamic array of Rect pointers.
 */
Rect** createRects(int& num_rects)
{
    cout << "\nPlease enter How Many Rectangles you want: ";
    cin >> num_rects;

    Rect** rectArray = new Rect*[num_rects];

    for (int i = 0; i < num_rects; i++)
    {
        int x1, y1, x2, y2;
        cout << "--- Rectangle " << i + 1 << " ---" << endl;
        cout << "Enter top-left corner -> x: ";
        cin >> x1;
        cout << "Enter top-left corner -> y: ";
        cin >> y1;

        cout << "Enter bottom-right corner -> x: ";
        cin >> x2;
        cout << "Enter bottom-right corner -> y: ";
        cin >> y2;
        rectArray[i] = new Rect(x1, y1, x2, y2);
    }
    return rectArray;
}

/**
 * Asks the user for the number of lines and their details,
 * then creates and returns the dynamic array of Line pointers.
 */
Line** createLines(int& num_lines)
{
    cout << "\nPlease enter How Many Lines you want: ";
    cin >> num_lines;

    Line** lineArray = new Line*[num_lines];

    for (int i = 0; i < num_lines; i++)
    {
        int x1, y1, x2, y2;
        cout << "--- Line " << i + 1 << " ---" << endl;
        cout << "Enter point 1 -> x: ";
        cin >> x1;
        cout << "Enter point 1 -> y: ";
        cin >> y1;

        cout << "Enter point 2 -> x: ";
        cin >> x2;
        cout << "Enter point 2 -> y: ";
        cin >> y2;

        lineArray[i] = new Line(x1, y1, x2, y2);
    }
    return lineArray;
}

/**
 * Asks the user for the number of triangles and their details,
 * then creates and returns the dynamic array of Triangle pointers.
 */
Triangle** createTriangles(int& num_triangles)
{
    cout << "\nPlease enter How Many Triangles you want: ";
    cin >> num_triangles;

    Triangle** triangleArray = new Triangle*[num_triangles];

    for (int i = 0; i < num_triangles; i++)
    {
        int x1, y1, x2, y2, x3, y3;
        cout << "--- Triangle " << i + 1 << " ---" << endl;
        cout << "Enter point 1 -> x: ";
        cin >> x1;
        cout << "Enter point 1 -> y: ";
        cin >> y1;

        cout << "Enter point 2 -> x: ";
        cin >> x2;
        cout << "Enter point 2 -> y: ";
        cin >> y2;

        cout << "Enter point 3 -> x: ";
        cin >> x3;
        cout << "Enter point 3 -> y: ";
        cin >> y3;
        triangleArray[i] = new Triangle(x1, y1, x2, y2, x3, y3);
    }
    return triangleArray;
}


// ============================ Main ============================= //

int main()
{
    initScreen();   // initialize ASCII screen

    // --- Create all shape arrays ---
    // Pass the 'num' variables by reference (&) so the functions can update them.

    int num_circles = 0;
    Circle** circleArray = createCircles(num_circles);

    int num_ellipses = 0;
    Ellipse** ellipseArray = createEllipses(num_ellipses);

    int num_rects = 0;
    Rect** rectArray = createRects(num_rects);

    int num_lines = 0;
    Line** lineArray = createLines(num_lines);

    int num_triangles = 0;
    Triangle** triangleArray = createTriangles(num_triangles);


    // --- Create Picture and Set Shapes Arrays ---
    Picture pic;

    pic.setCircles(num_circles, circleArray);
    pic.setEllipses(num_ellipses, ellipseArray);
    pic.setRect(num_rects, rectArray);
    pic.setLines(num_lines, lineArray);
    pic.setTriangles(num_triangles, triangleArray);

    cout << "\nPainting your picture..." << endl;
    pic.paint();

    renderScreen();

    return 0;
    // When pic is destroyed, its Destructor will automatically delete all the arrays and shapes.
}


//Circle:
//--------
//Center (x y): 30 10
//Radius: 10
//
//Ellipses
//------------
//Center (x y): 90 10
//Radii (rx ry): 15 8
//
//Rectangles
//-------------
//Top-left corner (x1 y1): 20 25
//Bottom-right corner (x2 y2): 40 35
//
//Lines
//-------
//Point 1 (x1 y1): 5 20
//Point 2 (x2 y2): 115 20
//
//Triangles
//--------------
//Point 1 (x1 y1): 80 35
//Point 2 (x2 y2): 110 35
//Point 3 (x3 y3): 95 25

