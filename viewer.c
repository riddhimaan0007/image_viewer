#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


int main(int argc, char *argv[]){ // changed
    if(argc != 2){
        printf("Usage: viewer image.ppm\n");
        return 1;
    }
    int width, height, channels;
    unsigned char *data = stbi_load(argv[1], &width, &height, &channels, 3);
    if(data == NULL){
        printf("Could not open %s\n", argv[1]);
        return 1;
    }
    printf("width = %d, height = %d\n", width, height);
    
    SDL_Init(SDL_INIT_VIDEO);
    
    double scale = 1.0;
    if (width > 1200) scale = 1200.0/width;
    if (height * scale > 700)  scale = 700.0/height;

    SDL_Window *pwindow = SDL_CreateWindow("Image Viewer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width * scale, height * scale, 0);
    
    SDL_Surface *pwinsurf = SDL_GetWindowSurface(pwindow);
    SDL_Surface *psurface = SDL_CreateRGBSurfaceWithFormat(0, width, height, 32, SDL_PIXELFORMAT_RGB888);

    

    SDL_Rect pixel = (SDL_Rect){0,0,1,1};
    Uint32 color = 0;
    
    int gray_mode = 0;
    int invert_mode = 0;
    int flip_mode = 0;
    int flip_vertical = 0;
    int rotation = 0;
    double zoom = 1.0;
    int brightness = 0;
    double contrast = 1.0;
    int pan_x = 0;
    int pan_y = 0;
    int redraw = 1;

    
    int app_running = 1;
    while(app_running){
        SDL_Event event;
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT) app_running = 0;
            if(event.type == SDL_KEYDOWN){
                if(event.key.keysym.sym == SDLK_ESCAPE) app_running = 0;
                if(event.key.keysym.sym == SDLK_g){
                    gray_mode = !gray_mode;   // flip 0 <-> 1
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_i){
                    invert_mode = !invert_mode;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_f){
                    flip_mode = !flip_mode;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_v){
                    flip_vertical = !flip_vertical;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_r){
                    rotation = (rotation + 1) % 4;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_EQUALS || event.key.keysym.sym == SDLK_KP_PLUS){
                    zoom *= 1.25;
                    if(zoom > 8.0) zoom = 8.0;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_MINUS || event.key.keysym.sym == SDLK_KP_MINUS){
                    zoom /= 1.25;
                    if(zoom < 0.25) zoom = 0.25;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_0){
                    zoom = 1.0;
                    pan_x = 0;
                    pan_y = 0;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_b){
                    brightness += 15;
                    if(brightness > 200) brightness = 200;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_n){
                    brightness -= 15;
                    if(brightness < -200) brightness = -200;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_c){
                    contrast += 0.1;
                    if(contrast > 3.0) contrast = 3.0;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_x){
                    contrast -= 0.1;
                    if(contrast < 0.2) contrast = 0.2;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_z){
                    brightness = 0;
                    contrast = 1.0;
                    redraw = 1;
                }

                int step = (int)(40 / zoom);
                if(step < 1) step = 1;

                if(event.key.keysym.sym == SDLK_LEFT){
                    pan_x -= step;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_RIGHT){
                    pan_x += step;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_UP){
                    pan_y -= step;
                    redraw = 1;
                }
                if(event.key.keysym.sym == SDLK_DOWN){
                    pan_y += step;
                    redraw = 1;
                }
            }
        }
        if(redraw){
            int out_w = (rotation == 1 || rotation == 3) ? height : width;
            int out_h = (rotation == 1 || rotation == 3) ? width : height;
            if(psurface->w != out_w || psurface->h != out_h){
                double r_scale = 1.0;
                if(out_w > 1200) r_scale = 1200.0/out_w;
                if(out_h * r_scale > 700) r_scale = 700.0/out_h;
                SDL_SetWindowSize(pwindow, out_w * r_scale, out_h * r_scale);
                pwinsurf = SDL_GetWindowSurface(pwindow);
            
                SDL_FreeSurface(psurface);
                psurface = SDL_CreateRGBSurfaceWithFormat(0, out_w, out_h, 32, SDL_PIXELFORMAT_RGB888);
            }
            
            SDL_LockSurface(psurface);
            Uint32 *dst = (Uint32 *)psurface->pixels;
            int pitch = psurface->pitch / 4;

            for(int y = 0; y < out_h; y++){
                for(int x = 0; x < out_w; x++){
                    int src_x = flip_mode ? width - 1 - x: x;
                    int src_y = flip_vertical ? height - 1 - y: y;

                    int fx = flip_mode ? out_w - 1 - x: x;
                    int fy = flip_vertical ? out_h - 1 - y: y;

                    if(rotation == 0){
                        src_x = fx;
                        src_y = fy;
                    } 
                    else if(rotation == 1){
                        src_x = fy;
                        src_y = height - 1 - fx;
                    }
                    else if(rotation == 2){
                        src_x = width - 1 - fx;
                        src_y = height - 1 - fy;
                    }
                    else{
                        src_x = width - 1 - fy;
                        src_y = fx;
                    }
                    unsigned char *p = data + (src_y * width + src_x) * 3;
                    Uint8 r = p[0], g = p[1], b = p[2];
                    if(gray_mode) r = g = b = (r + g + b) / 3;

                    if(invert_mode){
                        r = 255 - r;
                        g = 255 - g;
                        b = 255 - b;
                    }

                    int rr = (int)((r - 128) * contrast + 128 + brightness);
                    int gg = (int)((g - 128) * contrast + 128 + brightness);
                    int bb = (int)((b - 128) * contrast + 128 + brightness);

                    if(rr < 0) rr = 0;
                    if(rr > 255) rr = 255;

                    if(gg < 0) gg = 0;
                    if(gg > 255) gg = 255;

                    if(bb < 0) bb = 0;
                    if(bb > 255) bb = 255;

                    r = (Uint8)rr;
                    g = (Uint8)gg;
                    b = (Uint8)bb;

                    dst[y * pitch + x] = (r << 16) | (g << 8) | b;
            
                }
            }
            SDL_UnlockSurface(psurface);

            int crop_w = (int)(out_w/zoom);
            int crop_h = (int)(out_h/zoom);
            if(crop_w > out_w) crop_w = out_w;
            if(crop_h > out_h) crop_h = out_h;
            if(crop_w < 1) crop_w = 1;
            if(crop_h < 1) crop_h = 1;

            int src_x_off = (out_w - crop_w) / 2 + pan_x;
            int src_y_off = (out_h - crop_h) / 2 + pan_y;

            if(src_x_off < 0) src_x_off = 0;
            if(src_y_off < 0) src_y_off = 0;
            if(src_x_off > out_w - crop_w) src_x_off = out_w - crop_w;
            if(src_y_off > out_h - crop_h) src_y_off = out_h - crop_h;

            pan_x = src_x_off - (out_w - crop_w) / 2;
            pan_y = src_y_off - (out_h - crop_h) / 2;

            SDL_Rect src_rect = {
                src_x_off,
                src_y_off,
                crop_w,
                crop_h
            };

            SDL_FillRect(pwinsurf, NULL, 0);
            SDL_BlitScaled(psurface, &src_rect, pwinsurf, NULL);
            SDL_UpdateWindowSurface(pwindow);
            redraw = 0;
        }
        SDL_Delay(10);
    }
    stbi_image_free(data);

    SDL_DestroyWindow(pwindow);                // added
    SDL_Quit();                                // added
    return 0;
}
