#include "Shape.h"
#include <iostream>
#include <vector>


// Separate function to demonstrate Part 1: Array of pointers and polymorphism
void demonstration_polymorphism() {
    std::cout << "======================================================" << std::endl;
    std::cout << "DEMO: Direct Polymorphism via Array of Shape Pointers" << std::endl;
    std::cout << "======================================================" << std::endl;

    // Create an array of smart pointers to the base Shape class
    std::vector<std::unique_ptr<Shape>> polymorphic_array;
    
    // Add different derived types (Circle, Rectangle, Triangle)
    polymorphic_array.push_back(std::make_unique<Circle>(50.f, 100.f, 100.f, sf::Color::Cyan));
    polymorphic_array.push_back(std::make_unique<Rectangle>(120.f, 80.f, 50.f, 200.f, sf::Color::Green));
    polymorphic_array.push_back(std::make_unique<Triangle>(150.f, 100.f, 300.f, 50.f, sf::Color::Red));

    // Loop through the array and call printDetails() without knowing the actual type
    for (const auto& shapePtr : polymorphic_array) {
        shapePtr->printDetails();
    }
}


int main() {
    // 1. Display Part 1 (Polymorphism demo and console output)
    demonstration_polymorphism(); 
    
    // 2. Display Part 2 (Composition and actual drawing using SFML)
    std::cout << "\n======================================================" << std::endl;
    std::cout << "DEMO: Composition (Picture Class) and Actual Drawing" << std::endl;
    std::cout << "======================================================" << std::endl;

    Picture myPicture;
    
    // Custom colors definitions
    sf::Color customPink(255, 192, 203); 
    sf::Color customBlack = sf::Color::Black;

    // Focus point in the middle of the window (800x600)
    float centerX = 400.f;
    float centerY = 300.f;

    // 1. Big Circle (Dark Purple) - Outermost layer
    myPicture.addShape(std::make_unique<Circle>(250.f, centerX, centerY, sf::Color(100, 0, 150))); 

    // 2. Rectangle (Pink) - Inside the circle
    myPicture.addShape(std::make_unique<Rectangle>(300.f, 200.f, centerX - 150.f, centerY - 100.f, customPink));

    // 3. Triangle (Red) - Inside the rectangle
    // Apex position (centerX, centerY - 50.f)
    myPicture.addShape(std::make_unique<Triangle>(200.f, 150.f, centerX, centerY - 50.f, sf::Color::Red));
    
    // 4. Small Rectangle/Line (Black) - Innermost layer
    myPicture.addShape(std::make_unique<Rectangle>(50.f, 5.f, centerX - 25.f, centerY, customBlack));

    // Print details of all shapes in the container (required for composition demonstration)
    myPicture.printAllDetails();

    // Start the SFML window for drawing
    myPicture.drawAll();

    return 0;
}