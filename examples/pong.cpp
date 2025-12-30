#include "../p5c.h"

// Forward declarations
void setup();
void draw();
void KeyPressed();

PVector ball_position;
class Player {
public:
  int origX;
  int origY;
  int x;
  int y;
  int w;
  int h;
  int score = 0;
  Player(int x_, int y_, int w_, int h_) {
    x = x_;
    y = y_;
    w = w_;
    h = h_;
    origX = x;
    origY = y;
  }

  void draw() { rect(x, y, w, h); }

  void move(int dy) { y -= dy; }

  void move_up() { this->move(15); }
  void move_down() { this->move(-15); }

  bool bounce() {
    return ball_position.x >= x && ball_position.x <= x + w &&
           ball_position.y >= y && ball_position.y <= y + h;
  }

  void addScore(int sc) { score += sc; }

  void reset() {
    x = origX;
    y = origY;
  }
};

PVector ball_velocity;
Player *p1 = nullptr;
Player *p2 = nullptr;

enum GameState { START, COUNTDOWN, PLAYING };

int state = START;
int curtime = 0;
int counter = 0;

void reset_playground() {
  // Reset positions
  p1->reset();
  p2->reset();
  ball_position.set(p5c_width() / 2.0, p5c_height() / 2.0);

  // Choose random ball direction
  ball_velocity.random2D();
  ball_velocity.normalize();
  ball_velocity.mult(5);

  // If the ball is going more vertical than horizontal, invert
  if (ball_velocity.y > ball_velocity.x) {
    float new_x = ball_velocity.y;
    float new_y = ball_velocity.x;

    ball_velocity.set(new_x, new_y);
  }
}

void setup() {
  size(1470, 956);
  name("Pong Game Example");
  p1 = new Player(15, p5c_height() / 2 - 75, 15, 150);
  p2 = new Player(p5c_width() - 30, p5c_height() / 2.0 - 75, 15, 150);
  reset_playground();
}

void draw() {
  background(51);
  if (state == 0) {
    text("Press space to start the game"_s, p5c_width() / 2.0,
         p5c_height() / 2.0);
    return;
  }
  if (state == COUNTDOWN) {
    if (curtime == 0) {
      counter = 0;
      curtime = millis();
      text("3"_s, p5c_width() / 2, p5c_height() / 2);
    }
    if (curtime + 1000 <= millis()) {
      curtime = millis();
      counter++;
    }
    if (counter == 3) {
      state = PLAYING;
      counter = 0;
    } else {
      text(""_s + (3 - counter), p5c_width() / 2.0, p5c_height() / 2.0);
      return;
    }
  }

  // Draw the ball
  ball_position.add(ball_velocity);
  ellipse(ball_position.x, ball_position.y, 5, 5);

  // Draw players
  p1->draw();
  p2->draw();

  // Bounce the ball off players
  if (p1->bounce() || p2->bounce()) {
    ball_velocity.x = -ball_velocity.x;
  }

  // If the ball fell off the board on the right
  if (ball_position.x > p5c_width()) {
    state = COUNTDOWN;
    p1->addScore(1);
    reset_playground();
  }

  // If the ball fell off the board on the left
  if (ball_position.x < 0) {
    state = COUNTDOWN;
    p2->addScore(1);
    reset_playground();
  }

  // Bounce off top and bottom
  if (ball_position.y > p5c_height() || ball_position.y < 0) {
    ball_velocity.y = -ball_velocity.y;
  }

  // Draw scores
  text(""_s + p1->score, 20, 20);
  text(""_s + p2->score, p5c_width() - 20, 20);
}

void KeyPressed() {
  // Press 'q' to quit
  if (p5c_key() == 'q') {
    exit(0);
  }
  if (state == START) {
    // Start the countdown
    if (p5c_key() == ' ') {
      state = COUNTDOWN;
    }
  } else if (state == PLAYING) {
    if (p5c_key() == 'w') {
      p1->move_up();
    }
    if (p5c_key() == 's') {
      p1->move_down();
    }
    if (p5c_key() == 'i') {
      p2->move_up();
    }
    if (p5c_key() == 'k') {
      p2->move_down();
    }
  }
}

int main() {
  p5c_run(setup, draw, nullptr, nullptr, KeyPressed, nullptr);
  return 0;
}
