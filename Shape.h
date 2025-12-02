#pragma once

#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>
#include <iostream>

class Shape {
protected:
    sf::Color color;
public:
    virtual void draw(sf::RenderWindow& window) const = 0;
    
    virtual void printDetails() const = 0; 
    
    virtual ~Shape() = default;
};


class Rectangle : public Shape {
private:
    float width, height;
    float x, y; // موضع
public:
    Rectangle(float w, float h, float pos_x, float pos_y, const sf::Color& c);
    void draw(sf::RenderWindow& window) const override;
    void printDetails() const override;
};

class Circle : public Shape {
private:
    float radius;
    float x, y; 
public:
    Circle(float r, float pos_x, float pos_y, const sf::Color& c);
    void draw(sf::RenderWindow& window) const override;
    void printDetails() const override;
};

class Triangle : public Shape {
private:
    float base, height;
    float x, y; 
public:
    Triangle(float b, float h, float pos_x, float pos_y, const sf::Color& c);
    void draw(sf::RenderWindow& window) const override;
    void printDetails() const override;
};


class Picture {
private:
    
    std::vector<std::unique_ptr<Shape>> shapes;
public:
    
    void addShape(std::unique_ptr<Shape> shape);

    void drawAll() const;

    void printAllDetails() const;
};





