#ifndef OBSERVER_HPP
#define OBSERVER_HPP

#include <iostream>
#include <vector>
#include <algorithm>
#include <memory>
#include <functional>
#include <string>
#include <map>
#include <mutex>
#include <any>

// ============================================================================
// Classic Observer Pattern
// ============================================================================

namespace classic {
    class Subject;  // Forward declaration

    /**
     * @brief Observer interface
     */
    class Observer {
    public:
        virtual ~Observer() = default;
        virtual void update(const Subject& subject) = 0;
    };

    /**
     * @brief Subject (Observable) base class
     */
    class Subject {
    public:
        virtual ~Subject() = default;
        
        void attach(Observer* observer) {
            observers_.push_back(observer);
        }
        
        void detach(Observer* observer) {
            observers_.erase(
                std::remove(observers_.begin(), observers_.end(), observer),
                observers_.end()
            );
        }
        
    protected:
        void notify() {
            // Copy list to handle modifications during notification
            auto observers_copy = observers_;
            for (auto* observer : observers_copy) {
                observer->update(*this);
            }
        }
        
    private:
        std::vector<Observer*> observers_;
    };
}


// ============================================================================
// Weather Station Example
// ============================================================================

namespace weather {
    using namespace classic;

    /**
     * @brief Weather data structure
     */
    struct WeatherData {
        float temperature;
        float humidity;
        float pressure;
    };

    /**
     * @brief Weather station as the Subject
     */
    class WeatherStation : public Subject {
    public:
        void setMeasurements(float temp, float humidity, float pressure) {
            data_.temperature = temp;
            data_.humidity = humidity;
            data_.pressure = pressure;
            measurementsChanged();
        }
        
        const WeatherData& getData() const { return data_; }
        
    private:
        void measurementsChanged() {
            notify();
        }
        
        WeatherData data_{0.0f, 0.0f, 0.0f};
    };

    /**
     * @brief Display showing current conditions
     */
    class CurrentConditionsDisplay : public Observer {
    public:
        explicit CurrentConditionsDisplay(WeatherStation& station) 
            : station_(station) {
            station_.attach(this);
        }
        
        ~CurrentConditionsDisplay() {
            station_.detach(this);
        }
        
        void update(const Subject& subject) override {
            if (&subject == &station_) {
                auto& data = station_.getData();
                std::cout << "  CurrentConditions: " << data.temperature << "°C, "
                          << data.humidity << "% humidity\n";
            }
        }
        
    private:
        WeatherStation& station_;
    };

    /**
     * @brief Display showing statistics
     */
    class StatisticsDisplay : public Observer {
    public:
        explicit StatisticsDisplay(WeatherStation& station) 
            : station_(station) {
            station_.attach(this);
        }
        
        ~StatisticsDisplay() {
            station_.detach(this);
        }
        
        void update(const Subject& subject) override {
            if (&subject == &station_) {
                auto& data = station_.getData();
                readings_.push_back(data.temperature);
                
                float sum = 0;
                for (float t : readings_) sum += t;
                float avg = sum / readings_.size();
                
                std::cout << "  Statistics: Avg=" << avg << "°C, "
                          << "Min=" << *std::min_element(readings_.begin(), readings_.end())
                          << "°C, Max=" << *std::max_element(readings_.begin(), readings_.end())
                          << "°C\n";
            }
        }
        
    private:
        WeatherStation& station_;
        std::vector<float> readings_;
    };

    /**
     * @brief Display showing forecast
     */
    class ForecastDisplay : public Observer {
    public:
        explicit ForecastDisplay(WeatherStation& station)
            : station_(station) {
            station_.attach(this);
        }
        
        ~ForecastDisplay() {
            station_.detach(this);
        }
        
        void update(const Subject& subject) override {
            if (&subject == &station_) {
                auto& data = station_.getData();
                
                std::string forecast;
                if (data.pressure > 1020) {
                    forecast = "Nice weather ahead!";
                } else if (data.pressure > 1000) {
                    forecast = "Cooler weather coming.";
                } else {
                    forecast = "Watch out for rain!";
                }
                
                std::cout << "  Forecast: " << forecast << "\n";
                lastPressure_ = data.pressure;
            }
        }
        
    private:
        WeatherStation& station_;
        float lastPressure_ = 0;
    };
}


// ============================================================================
// Modern Observer with std::function
// ============================================================================

namespace modern {
    /**
     * @brief Subscription handle for safe unsubscription
     */
    class Subscription {
    public:
        Subscription() : id_(0), unsubscribe_(nullptr) {}
        
        Subscription(int id, std::function<void()> unsub) 
            : id_(id), unsubscribe_(std::move(unsub)) {}
        
        void unsubscribe() {
            if (unsubscribe_) {
                unsubscribe_();
                unsubscribe_ = nullptr;
            }
        }
        
        bool isActive() const { return unsubscribe_ != nullptr; }
        
    private:
        int id_;
        std::function<void()> unsubscribe_;
    };

    /**
     * @brief Generic observable with std::function callbacks
     */
    template <typename... Args>
    class Observable {
    public:
        using Callback = std::function<void(Args...)>;
        
        Subscription subscribe(Callback callback) {
            int id = nextId_++;
            callbacks_[id] = std::move(callback);
            
            return Subscription(id, [this, id] {
                callbacks_.erase(id);
            });
        }
        
        void notify(Args... args) {
            // Copy keys to allow unsubscription during notification
            std::vector<int> keys;
            for (const auto& [id, _] : callbacks_) {
                keys.push_back(id);
            }
            
            for (int id : keys) {
                auto it = callbacks_.find(id);
                if (it != callbacks_.end()) {
                    try {
                        it->second(args...);
                    } catch (const std::exception& e) {
                        std::cerr << "Observer exception: " << e.what() << "\n";
                    }
                }
            }
        }
        
        size_t subscriberCount() const { return callbacks_.size(); }
        
    private:
        std::map<int, Callback> callbacks_;
        int nextId_ = 0;
    };
}


// ============================================================================
// Event System
// ============================================================================

namespace events {
    /**
     * @brief Base event class
     */
    struct Event {
        virtual ~Event() = default;
        virtual std::string type() const = 0;
    };

    /**
     * @brief Click event
     */
    struct ClickEvent : Event {
        int x, y;
        ClickEvent(int x, int y) : x(x), y(y) {}
        std::string type() const override { return "click"; }
    };

    /**
     * @brief Key event
     */
    struct KeyEvent : Event {
        char key;
        bool pressed;
        KeyEvent(char k, bool p) : key(k), pressed(p) {}
        std::string type() const override { return "key"; }
    };

    /**
     * @brief Event dispatcher
     */
    class EventDispatcher {
    public:
        using Handler = std::function<void(const Event&)>;
        
        void subscribe(const std::string& eventType, Handler handler) {
            handlers_[eventType].push_back(std::move(handler));
        }
        
        void dispatch(const Event& event) {
            auto it = handlers_.find(event.type());
            if (it != handlers_.end()) {
                for (auto& handler : it->second) {
                    handler(event);
                }
            }
        }
        
    private:
        std::map<std::string, std::vector<Handler>> handlers_;
    };
}


// ============================================================================
// Property Change Observer
// ============================================================================

namespace property {
    /**
     * @brief Observable property that notifies on change
     */
    template <typename T>
    class Property {
    public:
        using ChangeCallback = std::function<void(const T& oldValue, const T& newValue)>;
        
        Property() = default;
        explicit Property(T value) : value_(std::move(value)) {}
        
        const T& get() const { return value_; }
        
        void set(T newValue) {
            if (value_ != newValue) {
                T oldValue = std::move(value_);
                value_ = std::move(newValue);
                notifyChange(oldValue, value_);
            }
        }
        
        void onChange(ChangeCallback callback) {
            callbacks_.push_back(std::move(callback));
        }
        
        operator const T&() const { return value_; }
        
        Property& operator=(T newValue) {
            set(std::move(newValue));
            return *this;
        }
        
    private:
        void notifyChange(const T& oldValue, const T& newValue) {
            for (auto& callback : callbacks_) {
                callback(oldValue, newValue);
            }
        }
        
        T value_{};
        std::vector<ChangeCallback> callbacks_;
    };
}


// ============================================================================
// Thread-Safe Observer
// ============================================================================

namespace thread_safe {
    /**
     * @brief Thread-safe observable
     */
    template <typename T>
    class ThreadSafeObservable {
    public:
        using Callback = std::function<void(const T&)>;
        
        int subscribe(Callback callback) {
            std::lock_guard<std::mutex> lock(mutex_);
            int id = nextId_++;
            callbacks_[id] = std::move(callback);
            return id;
        }
        
        void unsubscribe(int id) {
            std::lock_guard<std::mutex> lock(mutex_);
            callbacks_.erase(id);
        }
        
        void notify(const T& value) {
            std::map<int, Callback> callbacks_copy;
            {
                std::lock_guard<std::mutex> lock(mutex_);
                callbacks_copy = callbacks_;
            }
            
            for (auto& [id, callback] : callbacks_copy) {
                try {
                    callback(value);
                } catch (...) {
                    // Log error
                }
            }
        }
        
        size_t subscriberCount() {
            std::lock_guard<std::mutex> lock(mutex_);
            return callbacks_.size();
        }
        
    private:
        std::map<int, Callback> callbacks_;
        std::mutex mutex_;
        int nextId_ = 0;
    };
}


// ============================================================================
// Observer with Weak Pointers (Safe Memory Management)
// ============================================================================

namespace safe {
    /**
     * @brief Observer interface
     */
    class Observer : public std::enable_shared_from_this<Observer> {
    public:
        virtual ~Observer() = default;
        virtual void onNotify(const std::string& event, const std::any& data) = 0;
    };

    /**
     * @brief Subject using weak pointers for safe observer management
     */
    class Subject {
    public:
        void attach(std::shared_ptr<Observer> observer) {
            observers_.push_back(observer);
        }
        
        void detach(std::shared_ptr<Observer> observer) {
            // Remove expired weak_ptrs and the specified observer
            observers_.erase(
                std::remove_if(observers_.begin(), observers_.end(),
                    [&observer](const std::weak_ptr<Observer>& weak) {
                        auto locked = weak.lock();
                        return !locked || locked == observer;
                    }),
                observers_.end()
            );
        }
        
        void notify(const std::string& event, const std::any& data = {}) {
            // Clean up expired observers and notify live ones
            std::vector<std::shared_ptr<Observer>> live_observers;
            
            for (auto it = observers_.begin(); it != observers_.end(); ) {
                if (auto observer = it->lock()) {
                    live_observers.push_back(observer);
                    ++it;
                } else {
                    it = observers_.erase(it);
                }
            }
            
            for (auto& observer : live_observers) {
                observer->onNotify(event, data);
            }
        }
        
        size_t observerCount() const {
            size_t count = 0;
            for (const auto& weak : observers_) {
                if (!weak.expired()) ++count;
            }
            return count;
        }
        
    private:
        std::vector<std::weak_ptr<Observer>> observers_;
    };
}

#endif // OBSERVER_HPP
