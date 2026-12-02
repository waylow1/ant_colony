#pragma once

class Board {
private:
    int width_;
    int height_;

public:
    Board(int width, int height);
    void run() const noexcept;
};
 