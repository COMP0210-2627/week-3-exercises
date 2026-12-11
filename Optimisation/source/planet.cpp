#include "planet.hpp"
#include <cmath> 

using vec2 = Planet::vec2;

vec2 gravity_acceleration(vec2 pos1, vec2 pos2, float M)
{
    vec2 r = {pos2[0]-pos1[0], pos2[1]-pos1[1]};
    float r2 = r[0]*r[0] + r[1]*r[1];
    float r_mag = std::sqrt(r2);
    float A = M/r2;
    return {r[0]/r_mag * A, r[1]/r_mag*A};
}

vec2 forward_integrate_compensated(vec2 x, vec2 dxdt, float dt, vec2 &c)
{
    vec2 delta = {dxdt[0]*dt-c[0], dxdt[1]*dt-c[1]};
    vec2 x_prime = {x[0] + delta[0], x[1] + delta[1]};
    c = {x_prime[0] - x[0] - delta[0], x_prime[1] - x[1] - delta[1]};
    return x_prime;
}

vec2 forward_integrate(vec2 x, vec2 dxdt, float dt)
{
    return {x[0] + dxdt[0]*dt, x[1] + dxdt[1]*dt};
}

void Planet::update(vec2 star_pos, float star_mass, float dt)
{
    acc = gravity_acceleration(pos, star_pos, star_mass);
    vel = forward_integrate(vel, acc, dt);
    pos = forward_integrate(pos, vel, dt);
}

Planet::Planet(vec2 position, vec2 velocity) : pos(position), vel(velocity) {}