#include <iostream>
#include <string>

class ConcreteBase {
public:
    virtual ~ConcreteBase() = default;
#ifdef DYNAMIC_DESCRIPTION
    virtual
#endif
    std::string describe() const { return "Base equipment"; }
};
class ConcreteIndividual final : public ConcreteBase {
public:
    std::string describe() const
#ifdef DYNAMIC_DESCRIPTION
        override
#endif
    { return "Individual equipment"; }
};
class ConcreteTeam final : public ConcreteBase {
public:
    std::string describe() const
#ifdef DYNAMIC_DESCRIPTION
        override
#endif
    { return "Team equipment"; }
};

void show(const ConcreteBase& item) {
    std::cout << "reference: " << item.describe() << '\n';
}
void takeByValue(ConcreteBase item) {
    std::cout << "value: " << item.describe() << '\n';
}
int main() {
    ConcreteIndividual individual;
    ConcreteTeam team;
    show(individual);
    show(team);
    takeByValue(individual);
    takeByValue(team);
}
