#pragma once
#include <array>

class Planet
{
public:
    using vec2 = std::array<float, 2>;

    Planet(vec2 position, vec2 velocity);
    inline vec2 get_pos(){return pos;}
    inline vec2 get_vel(){return vel;}

    void update(vec2 star_pos, float star_mass, float dt);

private:
    vec2 pos;
    vec2 vel;
    vec2 carry_pos{0,0};
    vec2 carry_vel{0,0};
    vec2 acc{0,0};
};