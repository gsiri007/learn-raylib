class Player
{
  enum class State
  {
    resting,
    jumping,
    falling,
  };

  Rectangle rec;
  float     speed;
  Color     color;
  State     state;
  float     ceiling;


public:
  Player();

  const Rectangle& get_rec()   const { return rec; }
  const Color&     get_color() const { return color; }

  void jump();
  void update(const float dt);
  void reset();
};

