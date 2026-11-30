static float x,y,z,vx,vy,vz; static int grounded=1;
void reset(float a,float b,float c){x=a;y=b;z=c;vx=vy=vz=0;grounded=1;}
void step(float dx,float dy,int jump,float dt){
 if(dt>.05f)dt=.05f;if(dt<=0)return;
 if(grounded&&jump){vz=5.5f;grounded=0;}
 if(grounded){float speed=__builtin_sqrtf(vx*vx+vy*vy);float drop=(speed>2?speed:2)*7*dt;float f=speed>0?(speed-drop)/speed:0;if(f<0)f=0;vx*=f;vy*=f;}
 float len=__builtin_sqrtf(dx*dx+dy*dy);if(len>0.0001f){dx/=len;dy/=len;float wish=grounded?7.0f:1.5f;float add=wish-(vx*dx+vy*dy);float accel=(grounded?10.0f:12.0f)*7.0f*dt;if(accel>add)accel=add;if(accel>0){vx+=dx*accel;vy+=dy*accel;}}
 float speed=__builtin_sqrtf(vx*vx+vy*vy);if(speed>20){vx*=20/speed;vy*=20/speed;}
 x+=vx*dt;y+=vy*dt;vz-=15*dt;z+=vz*dt;
}
void resolve(float a,float b,float c,int ground,int bx,int by,int ceiling){x=a;y=b;z=c;grounded=ground;if(bx)vx=0;if(by)vy=0;if(ground||ceiling)vz=0;}
float getx(void){return x;}float gety(void){return y;}float getz(void){return z;}

int isgrounded(void){return grounded;}
float speed(void){return __builtin_sqrtf(vx*vx+vy*vy);}
