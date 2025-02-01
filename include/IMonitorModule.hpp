/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** IMonitorModule
*/

#ifndef IMONITORMODULE_HPP_
    #define IMONITORMODULE_HPP_
    #include <string>

// Interface IMonitorModule :
class IMonitorModule {
    public:
    virtual void update() = 0;
    virtual std::string getRawData() const = 0;
    /*
    virtual std::string getTitle() const = 0;
    virtual std::string getRawData() const = 0;
    virtual void display() const = 0;

    virtual bool isActive() const { return _isActive; }
    virtual void toggle() { }
    virtual void reset() { }
    */

    protected:
        bool        _isActive;
    private:
};

#endif /* !IMONITORMODULE_HPP_ */
