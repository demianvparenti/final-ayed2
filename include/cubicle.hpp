#ifndef CUBICLE_HPP
#define CUBICLE_HPP

#include <memory>
#include <vector>

class Cubicle
{
protected:
    int id;
    bool isAvailable;
    static int nextId;

public:
    Cubicle(int id, bool isAvailable);
    ~Cubicle();
    bool getAvailability();
    int getId();
    void showAllCubicles(const std::vector<std::shared_ptr<Cubicle>> &cubicles);
    void changeAvailability();
    static Cubicle createCubicle();
};

#endif