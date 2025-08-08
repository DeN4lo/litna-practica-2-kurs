#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <locale>

int main() {
    // Встановлення локалі для підтримки кирилиці
    std::locale::global(std::locale(""));
    
    sf::RenderWindow window(sf::VideoMode(800, 600), L"Годинник SFML");
    window.setFramerateLimit(60);

    // Завантаження шрифту, що підтримує кирилицю
    sf::Font font;
    if (!font.loadFromFile("OpenSans.ttf")) {
        // Спробуємо альтернативний шрифт
        if (!font.loadFromFile("C:/Windows/Fonts/OpenSans.ttf")) {
            return EXIT_FAILURE;
        }
    }

    // Кольори для стрілок
    sf::Color hourColor = sf::Color::Black;
    sf::Color minuteColor = sf::Color::Black;
    sf::Color secondColor = sf::Color::Red;

    // Параметри годинника
    const float radius = 200.f;
    const sf::Vector2f center(400.f, 300.f);
    bool digitalMode = false;
    bool minimized = false;
    int colorScheme = 0;

    // Цифровий час
    sf::Text digitalTime(L"", font, 50);
    digitalTime.setPosition(250.f, 400.f);
    digitalTime.setFillColor(sf::Color::White);

    // Інструкції
    sf::Text instructions(L"D: Режим | C: Колір | M: Згорнути", font, 20);
    instructions.setPosition(10.f, 10.f);

    // Головний цикл
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            
            // Обробка клавіш
            if (event.type == sf::Event::KeyPressed) {
                // Перемикання між режимами
                if (event.key.code == sf::Keyboard::D)
                    digitalMode = !digitalMode;
                
                // Згортання/відновлення вікна
                if (event.key.code == sf::Keyboard::M) {
                    minimized = !minimized;
                    window.setVisible(!minimized);
                }
                
                // Зміна кольорової схеми
                if (event.key.code == sf::Keyboard::C) {
                    colorScheme = (colorScheme + 1) % 3;
                    switch (colorScheme) {
                        case 0: // Класична
                            hourColor = sf::Color::Black;
                            minuteColor = sf::Color::Black;
                            secondColor = sf::Color::Red;
                            break;
                        case 1: // Контрастна
                            hourColor = sf::Color::Blue;
                            minuteColor = sf::Color::Green;
                            secondColor = sf::Color::Magenta;
                            break;
                        case 2: // Темна
                            hourColor = sf::Color::White;
                            minuteColor = sf::Color::White;
                            secondColor = sf::Color::Yellow;
                            break;
                    }
                }
            }
        }

        // Отримання поточного часу
        std::time_t now = std::time(nullptr);
        std::tm* timeinfo = std::localtime(&now);
        int hours = timeinfo->tm_hour;
        int minutes = timeinfo->tm_min;
        int seconds = timeinfo->tm_sec;

        // Очищення вікна
        window.clear(colorScheme == 2 ? sf::Color(30, 30, 30) : sf::Color(220, 220, 220));

        if (digitalMode) {
            // Відображення цифрового годинника
            std::wostringstream oss;
            oss << std::setw(2) << std::setfill(L'0') << hours << L":"
                << std::setw(2) << std::setfill(L'0') << minutes << L":"
                << std::setw(2) << std::setfill(L'0') << seconds;
            digitalTime.setString(oss.str());
            digitalTime.setFillColor(colorScheme == 2 ? sf::Color::White : sf::Color::Black);
            window.draw(digitalTime);
        } else {
            // Малювання аналогового годинника
            sf::CircleShape clockFace(radius);
            clockFace.setFillColor(sf::Color::White);
            clockFace.setOutlineThickness(2.f);
            clockFace.setOutlineColor(sf::Color::Black);
            clockFace.setPosition(center.x - radius, center.y - radius);
            window.draw(clockFace);

            // Поділки годинника
            for (int i = 0; i < 12; ++i) {
                float angle = i * 30.f * 3.14159f / 180.f;
                sf::RectangleShape mark(sf::Vector2f(4.f, 20.f));
                mark.setFillColor(sf::Color::Black);
                mark.setPosition(
                    center.x + (radius - 15.f) * sin(angle) - 2.f,
                    center.y - (radius - 15.f) * cos(angle) - 10.f
                );
                mark.setRotation(i * 30.f);
                window.draw(mark);
            }

            // Розрахунок кутів стрілок
            float hourAngle = (hours % 12 + minutes / 60.f) * 30.f;
            float minuteAngle = (minutes + seconds / 60.f) * 6.f;
            float secondAngle = seconds * 6.f;

            // Малювання годинної стрілки
            sf::VertexArray hourHand(sf::Triangles, 3);
            hourHand[0].position = center;
            hourHand[1].position = sf::Vector2f(
                center.x + 0.5f * radius * sin(hourAngle * 3.14159f / 180.f),
                center.y - 0.5f * radius * cos(hourAngle * 3.14159f / 180.f)
            );
            hourHand[2].position = sf::Vector2f(
                center.x - 0.1f * radius * cos(hourAngle * 3.14159f / 180.f),
                center.y - 0.1f * radius * sin(hourAngle * 3.14159f / 180.f)
            );
            for (int i = 0; i < 3; ++i) hourHand[i].color = hourColor;
            window.draw(hourHand);

            // Малювання хвилинної стрілки
            sf::VertexArray minuteHand(sf::Triangles, 3);
            minuteHand[0].position = center;
            minuteHand[1].position = sf::Vector2f(
                center.x + 0.7f * radius * sin(minuteAngle * 3.14159f / 180.f),
                center.y - 0.7f * radius * cos(minuteAngle * 3.14159f / 180.f)
            );
            minuteHand[2].position = sf::Vector2f(
                center.x - 0.1f * radius * cos(minuteAngle * 3.14159f / 180.f),
                center.y - 0.1f * radius * sin(minuteAngle * 3.14159f / 180.f)
            );
            for (int i = 0; i < 3; ++i) minuteHand[i].color = minuteColor;
            window.draw(minuteHand);

            // Малювання секундної стрілки
            sf::VertexArray secondHand(sf::Lines, 2);
            secondHand[0].position = center;
            secondHand[1].position = sf::Vector2f(
                center.x + 0.9f * radius * sin(secondAngle * 3.14159f / 180.f),
                center.y - 0.9f * radius * cos(secondAngle * 3.14159f / 180.f)
            );
            secondHand[0].color = secondColor;
            secondHand[1].color = secondColor;
            window.draw(secondHand);

            // Центральний кружечок
            sf::CircleShape centerCircle(5.f);
            centerCircle.setFillColor(secondColor);
            centerCircle.setPosition(center.x - 5.f, center.y - 5.f);
            window.draw(centerCircle);
        }

        // Відображення інструкцій
        instructions.setFillColor(colorScheme == 2 ? sf::Color::White : sf::Color::Black);
        window.draw(instructions);

        // Відображення вікна
        window.display();
    }

    return 0;
}