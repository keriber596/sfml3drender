#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <exception>
#include <cmath>
#include <vector>
#include "Mat4x4.h"
#include "ModelLoader.h"
#include "Camera.h"
#include "renderQueue.h"

int fps = 0;


sf::Vector2u wSize(WIDTH, HEIGHT);
sf::VideoMode wVideoMode(wSize, 32);
sf::String wTitle = "cool coobeeek";
sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), wTitle);

void drawModel( Camera camera, Polygon* polygons, int size, float& x, float& y, float& z, float& x1, float& y1, float& z1) {
    
    sf::VertexArray drawnPolygon1(sf::PrimitiveType::Lines, 2);
    sf::VertexArray drawnPolygon2(sf::PrimitiveType::Lines, 2);
    sf::VertexArray drawnPolygon3(sf::PrimitiveType::Lines, 2);
    drawnPolygon1[0].color = sf::Color::Black;
    drawnPolygon2[0].color = sf::Color::Black;
    drawnPolygon3[0].color = sf::Color::Black;
    drawnPolygon1[1].color = sf::Color::Black;
    drawnPolygon2[1].color = sf::Color::Black;
    drawnPolygon3[1].color = sf::Color::Black;
    for (int i{}; i < size; ++i) {
        //std::cout << i << std::endl;
        // 
        Vec4** v = get3DCoordinates(camera, polygons[i], x, y, z, x1, y1, z1);
        //if (isVisible(v)) {
            float* face = get2DCoordinates(v);

            drawnPolygon1[0].position = sf::Vector2f(face[0], face[1]);
            drawnPolygon2[0].position = sf::Vector2f(face[2], face[3]);
            drawnPolygon3[0].position = sf::Vector2f(face[4], face[5]);
            drawnPolygon1[1].position = sf::Vector2f(face[2], face[3]);
            drawnPolygon2[1].position = sf::Vector2f(face[4], face[5]);
            drawnPolygon3[1].position = sf::Vector2f(face[0], face[1]);
            window.draw(drawnPolygon1);
            window.draw(drawnPolygon2);
            window.draw(drawnPolygon3);
            delete[] face;
            face = nullptr;
        //}
        for (int i = 0; i < 3; i++) {
            delete v[i];
        }
        delete[] v;
    }
}

void drawModel2(Camera camera, Polygon* polygons, int size, float& x, float& y, float& z, float& x1, float& y1, float& z1) {
    sf::VertexArray drawnPolygon(sf::PrimitiveType::Triangles, 3);

    drawnPolygon[0].color = sf::Color::Green;
    drawnPolygon[1].color = sf::Color::Green;
    drawnPolygon[2].color = sf::Color::Green;
    for (int i{}; i < size; ++i) {
        //std::cout << i << std::endl;
        Vec4** v = get3DCoordinates(camera, polygons[i], x, y, z, x1, y1, z1);
        //if (isVisible(v)) {
            float* face = get2DCoordinates(v);

            drawnPolygon[0].position = sf::Vector2f(face[0], face[1]);
            drawnPolygon[1].position = sf::Vector2f(face[2], face[3]);
            drawnPolygon[2].position = sf::Vector2f(face[4], face[5]);
            window.draw(drawnPolygon);
            delete[] face;
            face = nullptr;
        //}
        for (int i = 0; i < 3; i++) {
            delete v[i];
        }
        delete[] v;
    }
}

void drawGorizon(Camera& camera) {
    sf::VertexArray basement(sf::PrimitiveType::TriangleStrip, 4);
    Vec4* points = new Vec4[4];
    points[0] = toCameraCoordinates(camera, Vec4(1, 0, 1));
    points[1] = toCameraCoordinates(camera, Vec4(1, 0, -1));
    points[2] = toCameraCoordinates(camera, Vec4(-1, 0, -1));
    points[3] = toCameraCoordinates(camera, Vec4(-1, 0, 1));
    basement[0].position = sf::Vector2f({ 0, HEIGHT });
    window.draw(basement);
}

int main() {

    Model3D model;
    Camera camera(0.f, 0.0f, 0.0f);
    
    model.loadObj("models/cube.obj");
    sizeScale(3.f, model);
    
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);
    sf::Mouse::setPosition({ WIDTH / 2, HEIGHT / 2 }, window);
    float x{}, y{}, z{};
    float x1{}, y1{}, z1{};
    Vec4 shift(0, 0, 1);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    window.close();
                else if (keyPressed->scancode == sf::Keyboard::Scancode::X)
                    x = x + 1.f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Y)
                    y = y + 1.f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Z)
                    z = z + 1.f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::W)
                    *camera.position.y = *camera.position.y - 0.01f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::S)
                    *camera.position.y = *camera.position.y + 0.01f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::A)
                    *camera.position.x = *camera.position.x - 0.01f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::D)
                    *camera.position.x = *camera.position.x + 0.01f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Q)
                    z1 = z1 - 2.f;
                else if (keyPressed->scancode == sf::Keyboard::Scancode::E)
                    z1 = z1 + 2.f;
                
            }
            if (const auto* mouseWheelScrolled = event->getIf<sf::Event::MouseWheelScrolled>())
            {
                if (mouseWheelScrolled->delta == -1) {
                    *camera.position.z = *camera.position.z - 0.01f;
                }
                else {
                    *camera.position.z = *camera.position.z + 0.01f;
                }
            }
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
            {
                sf::Vector2i localPosition = sf::Mouse::getPosition(window);
                x1 = ((WIDTH / 2 - localPosition.x)/WIDTH)*180;
                y1 = ((HEIGHT / 2 - localPosition.y)/HEIGHT)*180;
            }
            
        }

        window.clear(sf::Color::White);
        //drawModel2(camera,model.polygons, model.size, x, y, z, x1, y1, z1);
        drawModel(camera, model.polygons, model.size, x, y, z, x1, y1, z1);

        window.display();

        x = x + 0.f;
        if ( x == 360.f) {
           x = 0.f;
        }
        y = y + 0.f;
        if (y == 360.f) {
            y = 0.f;
        }
        z = z + 0.f;
        if (z == 360.f) {
            z = 0.f;
        }


        //x1 = x1 + 0.f;
        //if (x1 == 360.f) {
        //    x1 = 0.f;
        //}
        //y1 = y1 + 0.f;
        //if (y1 == 360.f) {
        //    y1 = 0.f;
        //}
        //z1 = z1 + 0.f;
        //if (z1 == 360.f) {
        //    z1 = 0.f;
        //}
    }
}