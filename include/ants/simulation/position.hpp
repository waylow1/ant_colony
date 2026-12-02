#pragma once

struct Position {
    int x = 0;
    int y = 0;
};

inline bool operator==(Position left, Position right) noexcept {
    return left.x == right.x && left.y == right.y;
}

inline bool operator!=(Position left, Position right) noexcept {
    return !(left == right);
}