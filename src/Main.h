#include "/home/codeleaded/System/Static/Library/WindowEngine.h"
#include "/home/codeleaded/System/Static/Library/Random.h"

//#define RAYTRACING_SHADOW
#define RAYTRACING_BOUNCE
#include "/home/codeleaded/System/Static/Library/Raytracing.h"

int Menu = 0;
float Speed = 10.0f;
Raytracing rt;

void Menu_Set(int m){
	if(Menu==0 && m==1){
		AlxWindow_Mouse_SetInvisible(&window);
		SetMouse((Vec2){ GetWidth() / 2,GetHeight() / 2 });
	}
	if(Menu==1 && m==0){
		AlxWindow_Mouse_SetVisible(&window);
	}
	
	Menu = m;
}

void Setup(AlxWindow* w){
	Menu_Set(1);

    rt = Raytracing_New(
        GetWidth(),
        GetHeight(),
        Camera_Make(
            Vec3D_New(0.0f,0.0f,0.0f),
            Vec3D_New(3.14 * 0.25f,0.0f,0.0f),
            90.0f
        )
    );

    Pixel colors[] = {
        BLUE,
        RED,
        YELLOW,
        ORANGE,
        GREEN
    };

    Raytracing_Add(
        &rt,
        (Raytracing_Object){
            .fn_hit = (char(*)(const struct Raytracing_Object* const,Raytracing_Hit* const,const float,const Vec3D,const Vec3D))Raytracing_Plane_Hit,
            .col = LIGHT_BLUE,
            .light = 0.0f,
            .bounces = RAYTRACING_BOUNCE_MAX,
            .rp = Raytracing_Plane_New(
                Vec3D_New(0.0f,-5.0f,0.0f),
                Vec3D_New(0.0f,1.0f,0.0f)
            )
        }
    );
    Raytracing_Add(
        &rt,
        (Raytracing_Object){
            .fn_hit = (char(*)(const struct Raytracing_Object* const,Raytracing_Hit* const,const float,const Vec3D,const Vec3D))Raytracing_Plane_Hit,
            .col = RED,
            .light = 0.0f,
            .bounces = RAYTRACING_BOUNCE_MAX,
            .rp = Raytracing_Plane_New(
                Vec3D_New(0.0f,5.0f,0.0f),
                Vec3D_New(0.0f,-1.0f,0.0f)
            )
        }
    );
    Raytracing_Add(
        &rt,
        (Raytracing_Object){
            .fn_hit = (char(*)(const struct Raytracing_Object* const,Raytracing_Hit* const,const float,const Vec3D,const Vec3D))Raytracing_Plane_Hit,
            .col = YELLOW,
            .light = 0.0f,
            .bounces = RAYTRACING_BOUNCE_MAX,
            .rp = Raytracing_Plane_New(
                Vec3D_New(-5.0f,0.0f,0.0f),
                Vec3D_New(1.0f,0.0f,0.0f)
            )
        }
    );
    Raytracing_Add(
        &rt,
        (Raytracing_Object){
            .fn_hit = (char(*)(const struct Raytracing_Object* const,Raytracing_Hit* const,const float,const Vec3D,const Vec3D))Raytracing_Plane_Hit,
            .col = ORANGE,
            .light = 0.0f,
            .bounces = RAYTRACING_BOUNCE_MAX,
            .rp = Raytracing_Plane_New(
                Vec3D_New(5.0f,0.0f,0.0f),
                Vec3D_New(-1.0f,0.0f,0.0f)
            )
        }
    );
    Raytracing_Add(
        &rt,
        (Raytracing_Object){
            .fn_hit = (char(*)(const struct Raytracing_Object* const,Raytracing_Hit* const,const float,const Vec3D,const Vec3D))Raytracing_Plane_Hit,
            .col = GREEN,
            .light = 0.0f,
            .bounces = RAYTRACING_BOUNCE_MAX,
            .rp = Raytracing_Plane_New(
                Vec3D_New(0.0f,0.0f,-5.0f),
                Vec3D_New(0.0f,0.0f,1.0f)
            )
        }
    );
    Raytracing_Add(
        &rt,
        (Raytracing_Object){
            .fn_hit = (char(*)(const struct Raytracing_Object* const,Raytracing_Hit* const,const float,const Vec3D,const Vec3D))Raytracing_Plane_Hit,
            .col = LIGHT_GREEN,
            .light = 0.0f,
            .bounces = RAYTRACING_BOUNCE_MAX,
            .rp = Raytracing_Plane_New(
                Vec3D_New(0.0f,0.0f,5.0f),
                Vec3D_New(0.0f,0.0f,-1.0f)
            )
        }
    );

    Raytracing_Add(
        &rt,
        (Raytracing_Object){
            .fn_hit = (char(*)(const struct Raytracing_Object* const,Raytracing_Hit* const,const float,const Vec3D,const Vec3D))Raytracing_AABox_Hit,
            .col = BLUE,
            .light = 0.0f,
            .bounces = 0ULL,
            .raab = Raytracing_AABox_New(
                Vec3D_New(0.0f,0.0f,2.0f),
                Vec3D_New(1.0f,1.0f,1.0f)
            )
        }
    );
}
void Update(AlxWindow* w){
    if(Menu==1){
		Camera_Focus_S(&rt.cam,GetMouseBefore(),GetMouse(),GetScreenRect().d,1.0f);
		Camera_Update(&rt.cam);
		SetMouse((Vec2){ GetWidth() / 2,GetHeight() / 2 });
	}

    if(Stroke(ALX_MOUSE_L).DOWN){
        //const float range = 100.0f;
        //const Vec3D dir = Vec3D_Mul(rt.cam.ld,range);
        //const Raytracing_Hit rh = Raytracing_Cast_S(&rt,0U,0.0f,1U,0.0f,rt.cam.p,dir);
        //
        //if(rh.t < range){
        //    rt.pl_p = rh.pos;
        //}else{
        //    rt.pl_p = Vec3D_Add(rt.cam.p,dir);
        //}
    }

    if(rt.w != GetWidth() || rt.h != GetHeight())
        Raytracing_Resize(&rt,GetWidth(),GetHeight());
	
	if(Stroke(ALX_KEY_ESC).PRESSED)
		Menu_Set(!Menu);
	
	if(Stroke(ALX_KEY_W).DOWN)
		rt.cam.p = Vec3D_Add(rt.cam.p,Vec3D_Mul(Vec3D_New(rt.cam.fd.x,0.0f,rt.cam.fd.z),Speed * w->ElapsedTime));
	if(Stroke(ALX_KEY_S).DOWN)
		rt.cam.p = Vec3D_Sub(rt.cam.p,Vec3D_Mul(Vec3D_New(rt.cam.fd.x,0.0f,rt.cam.fd.z),Speed * w->ElapsedTime));
	if(Stroke(ALX_KEY_A).DOWN)
		rt.cam.p = Vec3D_Add(rt.cam.p,Vec3D_Mul(Vec3D_New(rt.cam.sd.x,0.0f,rt.cam.sd.z),Speed * w->ElapsedTime));
	if(Stroke(ALX_KEY_D).DOWN)
		rt.cam.p = Vec3D_Sub(rt.cam.p,Vec3D_Mul(Vec3D_New(rt.cam.sd.x,0.0f,rt.cam.sd.z),Speed * w->ElapsedTime));
	if(Stroke(ALX_KEY_R).DOWN)
		rt.cam.p.y += Speed * w->ElapsedTime;
	if(Stroke(ALX_KEY_F).DOWN)
		rt.cam.p.y -= Speed * w->ElapsedTime;

    Raytracing_Update(&rt,w->ElapsedTime);
    Raytracing_Render(&rt);

    Sprite rt_sp = Sprite_By(rt.w,rt.h,rt.buffer);
    Sprite_Render(WINDOW_STD_ARGS,&rt_sp,0.0f,0.0f);
}
void Delete(AlxWindow* w){
    Raytracing_Free(&rt);
}

int main(){
    if(Create("Raytracing on Objects",900,500,2,2,Setup,Update,Delete))
        Start();
    return 0;
}