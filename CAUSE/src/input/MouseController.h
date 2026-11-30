#pragma once

namespace cause {

class MouseController {
public:
    void moveRelative(int dx, int dy);
    void leftClick();
    void rightClick();
    void middleDown();
    void middleUp();
};

}
