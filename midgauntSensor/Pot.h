class Pot{
  public:
  Pot(int pin);

  void begin();
  int update();

  private:
  int _pin;

  private:
};