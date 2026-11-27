#include <iostream>
#include <memory>
#include <vector>

class DemoItem {
public:
#ifdef FIXED_DESTRUCTOR
    virtual
#endif
    ~DemoItem() { std::clog << "DemoItem dtor\n"; }
private:
    int code_ = 1;
};
class DemoTeam final : public DemoItem {
public:
    ~DemoTeam() { std::clog << "DemoTeam dtor\n"; }
private:
    std::vector<int> resource_ = std::vector<int>(20, 0);
};
int main() {
    std::vector<std::unique_ptr<DemoItem>> items;
    items.push_back(std::make_unique<DemoTeam>());
    items.push_back(std::make_unique<DemoTeam>());
    items.clear();
}
