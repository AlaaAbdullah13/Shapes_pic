#include "Shape.h"

// -------------------------------------------------------------------
// Rectangle Implementation
// -------------------------------------------------------------------
Rectangle::Rectangle(float w, float h, float pos_x, float pos_y, const sf::Color& c)
    : width(w), height(h), x(pos_x), y(pos_y) {
    color = c;
}
void Rectangle::draw(sf::RenderWindow& window) const {
    sf::RectangleShape rect(sf::Vector2f(width, height));
    rect.setFillColor(color);
    rect.setPosition(x, y);
    window.draw(rect);
}
void Rectangle::printDetails() const {
    std::cout << "[Rectangle] W:" << width << ", H:" << height << ", Pos:(" << x << "," << y << ")" << std::endl;
}

// -------------------------------------------------------------------
// Circle Implementation
// -------------------------------------------------------------------
Circle::Circle(float r, float pos_x, float pos_y, const sf::Color& c)
    : radius(r), x(pos_x), y(pos_y) {
    color = c;
}
void Circle::draw(sf::RenderWindow& window) const {
    sf::CircleShape circle(radius);
    circle.setFillColor(color);
    circle.setPosition(x - radius, y - radius); 
    window.draw(circle);
}
void Circle::printDetails() const {
    std::cout << "[Circle] Radius:" << radius << ", Center:(" << x << "," << y << ")" << std::endl;
}

// -------------------------------------------------------------------
// Triangle Implementation
// -------------------------------------------------------------------
Triangle::Triangle(float b, float h, float pos_x, float pos_y, const sf::Color& c)
    : base(b), height(h), x(pos_x), y(pos_y) {
    color = c;
}
void Triangle::draw(sf::RenderWindow& window) const {
    sf::ConvexShape triangle;
    triangle.setPointCount(3);
    triangle.setFillColor(color);
    
    triangle.setPoint(0, sf::Vector2f(x, y));                       
    triangle.setPoint(1, sf::Vector2f(x - base / 2.f, y + height)); 
    triangle.setPoint(2, sf::Vector2f(x + base / 2.f, y + height)); 

    window.draw(triangle);
}
void Triangle::printDetails() const {
    std::cout << "[Triangle] Base:" << base << ", H:" << height << ", Top:(" << x << "," << y << ")" << std::endl;
}

// -------------------------------------------------------------------
// Picture Implementation (Composition)
// -------------------------------------------------------------------

void Picture::addShape(std::unique_ptr<Shape> shape) {
    shapes.push_back(std::move(shape));
}

void Picture::printAllDetails() const {
    std::cout << "--- Printing Picture Details (Composition/Aggregation) ---" << std::endl;
    for (const auto& shape : shapes) {
        shape->printDetails(); 
    }
}

void Picture::drawAll() const {
    sf::RenderWindow window(sf::VideoMode(800, 600), "OOP Shapes Demo");
    sf::Color customPurple(128, 0, 128); 
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(customPurple); 

        for (const auto& shape : shapes) {
            shape->draw(window);
        }

        window.display();
    };  
