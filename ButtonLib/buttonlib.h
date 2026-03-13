#ifndef BUTTON_LIB_H
#define BUTTON_LIB_H

#include <Arduino.h>
#include <functional>

// Типы событий кнопки
enum ButtonEvent {
    BUTTON_PRESSED,      // Кнопка нажата
    BUTTON_RELEASED,     // Кнопка отпущена
    BUTTON_CLICK_SHORT,  // Короткое нажатие
    BUTTON_CLICK_LONG,   // Длинное нажатие
    BUTTON_HOLD,         // Удержание (периодическое событие)
    BUTTON_HOLD_START,   // Начало удержания
    BUTTON_HOLD_END      // Конец удержания
};

// Класс для работы с одной кнопкой
class Button {
private:
    uint8_t pin;
    bool pullup;                // true - INPUT_PULLUP, false - INPUT_PULLDOWN
    unsigned long debounceDelay;
    unsigned long longPressTime;
    unsigned long holdInterval;
    
    // Переменные состояния
    bool lastState;
    bool currentState;
    bool _isPressed;            // <-- ИЗМЕНЕНО: добавлен подчеркивание
    unsigned long pressStartTime;
    unsigned long lastHoldEventTime;
    
    // Callback функции
    std::function<void(ButtonEvent)> eventCallback;
    
    // Внутренние методы
    bool readPin();
    void handleEvent(ButtonEvent event);
    
public:
    // Конструктор
    Button(uint8_t pin, bool pullup = true, unsigned long debounce = 50);
    
    // Настройка временных параметров
    void setLongPressTime(unsigned long ms);
    void setHoldInterval(unsigned long ms);
    
    // Установка callback
    void onEvent(std::function<void(ButtonEvent)> callback);
    
    // Основной метод для вызова в loop
    void update();
    
    // Получение текущего состояния
    bool isPressed() const;          // <-- метод остается
    unsigned long getPressDuration() const;
    
    // Деструктор
    ~Button() = default;
};

// Класс для управления несколькими кнопками
class ButtonManager {
private:
    static const int MAX_BUTTONS = 10;
    Button* buttons[MAX_BUTTONS];
    int buttonCount;
    
public:
    ButtonManager();
    
    // Добавление кнопки
    bool addButton(Button* button);
    
    // Обновление всех кнопок
    void updateAll();
    
    // Получение количества кнопок
    int getCount() const;
};

#endif // BUTTON_LIB_H