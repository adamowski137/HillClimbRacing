struct Vec2 {
  float x;
  float y;
  Vec2() : x(0), y(0) {}
  Vec2(float x, float y) : x(x), y(y) {}

  Vec2 operator*(float a) { return {x * a, y * a}; }
  Vec2 operator/(float a) { return {x / a, y / a}; }
  Vec2 operator+(const Vec2 &a) { return {a.x + x, a.y + y}; }
  Vec2 operator-(const Vec2 &a) { return {x - a.x, a.y - y}; }

  void operator*=(float a) { *this = (*this) * a; }
  void operator/=(float a) { *this = (*this) / a; }
  void operator+=(const Vec2 &a) { *this = (*this) + a; }
  void operator-=(const Vec2 &a) { *this = (*this) - a; }
};
