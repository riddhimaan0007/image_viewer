#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>


int main(int argc, char *argv[]){ // changed
    if(argc != 2){
        printf("Usage: viewer image.ppm\n");
        return 1;
    }
    FILE *in = fopen(argv[1], "rb");
    if(in == NULL){
        printf("Could not open %s\n", argv[1]);
        return 1;
    }

    char *pthroway = calloc(1000, sizeof(char));
    // Read first line (specifier P3 or P6 - ignore here)
    fgets(pthroway, 1000, in);
    // Read second line (comment)
    
    // Read third line (dimensions: width / height)
    char *pdimensions = calloc(1000, sizeof(char));
    fgets(pdimensions, 1000, in);
    // Read fourth line (max color value - ignore it)
    fgets(pthroway, 1000, in);
    free(pthroway);

    int width = -1;
    int height = -1;

    sscanf(pdimensions, "%d %d\n", &width, &height);
    free(pdimensions);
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
    
    unsigned char *data = malloc(width * height * 3);
    fread(data, 1, width * height * 3, in);
    fclose(in);

    int gray_mode = 0;
    int invert_mode = 0;
    int flip_mode = 0;
    int flip_vertical = 0;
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
            }
        }
        if(redraw){
            for(int y = 0; y < height; y++){
                for(int x = 0; x < width; x++){
                    int src_x = flip_mode ? width - 1 - x: x;
                    int src_y = flip_vertical ? height - 1 - y: y;
                    unsigned char *p = data + (src_y * width + src_x) * 3;
                    Uint8 r = p[0], g = p[1], b = p[2];
                    if(gray_mode) r = g = b = (r + g + b) / 3;

                    if(invert_mode){
                        r = 255 - r;
                        g = 255 - g;
                        b = 255 - b;
                    }
                    pixel.x = x;
                    pixel.y = y;
                    SDL_FillRect(psurface, &pixel, SDL_MapRGB(psurface->format, r, g, b));
                }
            }
            SDL_BlitScaled(psurface, NULL, pwinsurf, NULL);
            SDL_UpdateWindowSurface(pwindow);
            redraw = 0;
        }
        SDL_Delay(10);
    }
    free(data);

    SDL_DestroyWindow(pwindow);                // added
    SDL_Quit();                                // added
    return 0;
}
