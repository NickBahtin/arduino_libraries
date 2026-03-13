#include "ButtonLib.h"

// ==================== Реализация Button ====================

Button::Button(uint8_t pin, bool pullup, unsigned long debounce) 
    : pin(pin)
    , pullup(pullup)
    , debounceDelay(debounce)
    , longPressTime(3000)        // по умолчанию 3 секунды
    , holdInterval(100)           // по умолчанию 100 мс
    , lastState(HIGH)
    , currentState(HIGH)
    , _isPressed(false)           // <-- ИЗМЕНЕНО
    , pressStartTime(0)
    , lastHoldEventTime(0)
    , eventCallback(nullptr)
{
    // Настройка пина
    pinMode(pin, pullup ? INPUT_PULLUP : INPUT_PULLDOWN);
    
    // Инициализация состояния
    lastState = readPin();
    currentState = lastState;
}

void Button::setLongPressTime(unsigned long ms) {
    longPressTime = ms;
}

void Button::setHoldInterval(unsigned long ms) {
    holdInterval = ms;
}

void Button::onEvent(std::function<void(ButtonEvent)> callback) {
    eventCallback = callback;
}

bool Button::readPin() {
    return digitalRead(pin);
}

void Button::handleEvent(ButtonEvent event) {
    if (eventCallback) {
        eventCallback(event);
    }
}

void Button::update() {
    // Чтение текущего состояния с антидребезгом
    bool reading = readPin();
    
    if (reading != lastState) {
        delay(debounceDelay);  // Простая задержка для антидребезга
        reading = readPin();
    }
    
    if (reading != currentState) {
        currentState = reading;
        
        if (currentState == LOW) {  // Кнопка нажата (для INPUT_PULLUP)
            if (!_isPressed) {           // <-- ИЗМЕНЕНО
                _isPressed = true;       // <-- ИЗМЕНЕНО
                pressStartTime = millis();
                lastHoldEventTime = pressStartTime;
                handleEvent(BUTTON_PRESSED);
                handleEvent(BUTTON_HOLD_START);
            }
        } else {  // Кнопка отпущена
            if (_isPressed) {             // <-- ИЗМЕНЕНО
                _isPressed = false;       // <-- ИЗМЕНЕНО
                unsigned long pressDuration = millis() - pressStartTime;
                
                handleEvent(BUTTON_RELEASED);
                handleEvent(BUTTON_HOLD_END);
                
                if (pressDuration < longPressTime) {
                    handleEvent(BUTTON_CLICK_SHORT);
                } else {
                    handleEvent(BUTTON_CLICK_LONG);
                }
            }
        }
    }
    
    // Обработка удержания (периодические события во время удержания)
    if (_isPressed && holdInterval > 0) {   // <-- ИЗМЕНЕНО
        unsigned long currentTime = millis();
        if (currentTime - lastHoldEventTime >= holdInterval) {
            lastHoldEventTime = currentTime;
            handleEvent(BUTTON_HOLD);
        }
    }
    
    lastState = reading;
}

bool Button::isPressed() const {            // <-- метод остается без изменений
    return _isPressed;                       // <-- ИЗМЕНЕНО
}

unsigned long Button::getPressDuration() const {
    if (_isPressed) {                         // <-- ИЗМЕНЕНО
        return millis() - pressStartTime;
    }
    return 0;
}

// ==================== Реализация ButtonManager ====================

ButtonManager::ButtonManager() : buttonCount(0) {
    for (int i = 0; i < MAX_BUTTONS; i++) {
        buttons[i] = nullptr;
    }
}

bool ButtonManager::addButton(Button* button) {
    if (buttonCount < MAX_BUTTONS && button != nullptr) {
        buttons[buttonCount++] = button;
        return true;
    }
    return false;
}

void ButtonManager::updateAll() {
    for (int i = 0; i < buttonCount; i++) {
        if (buttons[i] != nullptr) {
            buttons[i]->update();
        }
    }
}

int ButtonManager::getCount() const {
    return buttonCount;
}