#include <raylib.h>
#include <cmath>
struct Planet{
  float x,y;
  float radius;
  Color color;
  float gravity;
  float vx,vy;
  bool movable;
};
void ApplyGravity(Planet& attractor, Planet& body,float dt){
  if(attractor.gravity==0.0f) return;

  float dx = attractor.x - body.x;
  float dy = attractor.y - body.y;
  float dist = sqrtf(dx*dx+dy*dy);
  if(dist<attractor.radius+body.radius) return;
  float clampDist=fmaxf(dist,attractor.radius);
  float force=attractor.gravity/(clampDist*clampDist);
  body.vx+=force*(dx/dist)*dt;
  body.vy+=force*(dx/dist)*dt;
}
int main(){
    InitWindow(800, 800, "Ball");
    SetTargetFPS(24);
    //planet define
    Planet jupiter={400,400,70,BLACK,50000000.0f,0,0,false};
    Planet earth={100,100,30,BLUE,20000,0,0,true};
    Planet mars={200,200,32,RED,0,0,0,true};

    while(WindowShouldClose() == false){
      float dt=GetFrameTime();
      ApplyGravity(jupiter,earth,dt);
      ApplyGravity(jupiter,mars,dt);
      if(IsKeyPressed(KEY_Q)){break;}

      //dampening to stop overthrowing
      earth.vx*=0.98f;
      earth.vy*=0.98f;
      //posi update
      if(earth.movable==true)
      {
        earth.x+=earth.vx*dt;
        earth.y+=earth.vy*dt;
      }
        
        // Drawing Here
        BeginDrawing();
        ClearBackground(GREEN);
        DrawCircle(jupiter.x,jupiter.y,jupiter.radius,jupiter.color);
        DrawCircle(earth.x,earth.y,earth.radius,earth.color);
        DrawCircle(mars.x,mars.y,mars.radius,mars.color);

        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}

