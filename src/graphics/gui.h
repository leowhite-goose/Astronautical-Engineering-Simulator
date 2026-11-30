#ifndef GUI_C
#define GUI_C

SDL_HitTestResult HitTestCallback(SDL_Window *window, const SDL_Point *area, void *data) // https://gist.github.com/dele256/901dd1e8f920327fc457a538996f2a29
{
    int width, height;
    SDL_GetWindowSize(window, &width, &height);

    if(area->y < MOUSE_GRAB_PADDING)
    {
        if(area->x < MOUSE_GRAB_PADDING)
        {
            return SDL_HITTEST_RESIZE_TOPLEFT;
        }
        else if(area->x > width - MOUSE_GRAB_PADDING)
        {
            return SDL_HITTEST_RESIZE_TOPRIGHT;
        }
        else
        {
            return SDL_HITTEST_RESIZE_TOP;
        }
    }
    else if(area->y > height - MOUSE_GRAB_PADDING)
    {
        if(area->x < MOUSE_GRAB_PADDING)
        {
            return SDL_HITTEST_RESIZE_BOTTOMLEFT;
        }
        else if(area->x > width - MOUSE_GRAB_PADDING)
        {
            return SDL_HITTEST_RESIZE_BOTTOMRIGHT;
        }
        else
        {
            return SDL_HITTEST_RESIZE_BOTTOM;
        }
    }
    else if(area->x < MOUSE_GRAB_PADDING)
    {
        return SDL_HITTEST_RESIZE_LEFT;
    }
    else if(area->x > width - MOUSE_GRAB_PADDING)
    {
        return SDL_HITTEST_RESIZE_RIGHT;
    }
    else if(area->y < MOUSE_GRAB_PADDING * 3)
    {
        return SDL_HITTEST_DRAGGABLE;
    }

    return SDL_HITTEST_NORMAL; // SDL_HITTEST_DRAGGABLE
}

Uint32 power_of_two(uint32 input) {
    float exponent = SDL_logf(input) / SDL_logf(2); // https://stackoverflow.com/questions/11054740/logarithm-function-of-an-arbitrary-integer-base-in-c
    Uint32 output = SDL_powf(2, SDL_ceil(exponent));
    return output;
}

bool coords_in_rectf(float x, float y, float rect[4]) { // rect[4] = {x,y,w,h};
    if ((rect[0] <= x) && (x <= rect[0] + rect[2]) && (rect[1] <= y) && (y <= rect[1] + rect[3])) {
        return true;
    } else {
        return false;
    }
}

static int SDLCALL write_gui_buffer_worker_thread(void *data) {
    //if (root_gui_gl_texture_to_render = 0) {
    glBindTexture(GL_TEXTURE_2D, root_gui_gl_texture_0);
    //} else {
    //glBindTexture(GL_TEXTURE_2D, root_gui_gl_texture_0);
    //}
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Use blurry texture mapping (replace GL_LINEAR with GL_NEAREST for blocky)
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, root_gui_surface->w, root_gui_surface->h, 0,  GL_RGBA, GL_UNSIGNED_BYTE, data); // https://registry.khronos.org/OpenGL-Refpages/gl4/html/glTexImage2D.xhtml -- super unoptimal (reduces FPS by ALOT)
    glBindTexture(GL_TEXTURE_2D, 0);
    return 0;
}

void gl_render_root_gui(float window_width, float window_height) { // https://stackoverflow.com/questions/28880562/rendering-text-with-sdl2-and-opengl
    float x_scale = (gui_texture_res/GUI_RESOLUTION_SCALE)/window_width; // GUI_RESOLUTION_SCALE
    float y_scale = (gui_texture_res/GUI_RESOLUTION_SCALE)/window_height;
    float x_offset = (gui_texture_res/GUI_RESOLUTION_SCALE)/window_width - 1;
    float y_offset = 1 - (gui_texture_res/GUI_RESOLUTION_SCALE)/window_height;
    float quad_vertices[8] = {
        -x_scale + x_offset, -y_scale + y_offset,
        x_scale + x_offset, -y_scale + y_offset,
        x_scale + x_offset, y_scale + y_offset,
        -x_scale + x_offset, y_scale + y_offset
    };
    float tex_coords[8] = {
        0, 1,
        1, 1,
        1, 0,
        0, 0
    };
    //SDL_Thread *write_gui_buffer_thread = SDL_CreateThread(write_gui_buffer_worker_thread, "guibuffwrite", root_gui_surface->pixels);
    //if (root_gui_gl_texture_to_render == 1) {
        glBindTexture(GL_TEXTURE_2D, root_gui_gl_texture_0);
    //} else {
        //glBindTexture(GL_TEXTURE_2D, root_gui_gl_texture_1);
    //}
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, root_gui_surface->w, root_gui_surface->h, GL_RGBA, GL_UNSIGNED_BYTE, root_gui_surface->pixels); // https://stackoverflow.com/questions/2405734/difference-between-gltexsubimage-and-glteximage-function-in-opengl
    /*if (root_gui_gl_texture_to_render == 1) {
        glBindTexture(GL_TEXTURE_2D, root_gui_gl_texture_1);
        root_gui_gl_texture_to_render = 0;
    } else {
        glBindTexture(GL_TEXTURE_2D, root_gui_gl_texture_0);
        root_gui_gl_texture_to_render = 1;
    }*/

    float gui_data[24] = {
        -x_scale + x_offset, -y_scale + y_offset, 0, 1, // top left
        x_scale + x_offset, -y_scale + y_offset, 1, 1, // top right
        x_scale + x_offset, y_scale + y_offset, 1, 0, // bottom right

        -x_scale + x_offset, y_scale + y_offset, 0, 0, // bottom left
        -x_scale + x_offset, -y_scale + y_offset, 0, 1, // top left
        x_scale + x_offset, y_scale + y_offset, 1, 0 // bottom right
    };
    //glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 24, &gui_data[0], GL_DYNAMIC_DRAW);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * 24, &gui_data[0]); // glMapBuffer?
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2* sizeof(float)));
    glEnableVertexAttribArray(1);
    //glBindBuffer(GL_ARRAY_BUFFER, 0);
    //glBindVertexArray(0);

    glUseProgram(tex_shader_program);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glUseProgram(0);

    glBindTexture(GL_TEXTURE_2D, 0);
}

void onscreen_overlay(int cam_speed, int pan_sensitivity, int last_fps, int last_tps, uint16 window_width, uint16 window_height) {
    if ((SDL_max(root_window_width*GUI_RESOLUTION_SCALE, root_window_height*GUI_RESOLUTION_SCALE) > gui_texture_res) || (SDL_max(root_window_width*GUI_RESOLUTION_SCALE, root_window_height*GUI_RESOLUTION_SCALE) * 2 < gui_texture_res)) { // if significant window rescaling
        gui_texture_res = power_of_two(SDL_max(root_window_width*GUI_RESOLUTION_SCALE, root_window_height*GUI_RESOLUTION_SCALE)); // to-do: account for max supported resolution, like with webgl for browsers
        if (gui_texture_res > 2048) {
            gui_texture_res = 2048;
        }
        SDL_Log("GUI Res : %d (%d, %d)", gui_texture_res, root_window_width, root_window_height);
        SDL_DestroySurface(root_gui_surface);
        root_gui_surface =  SDL_CreateSurface(gui_texture_res, gui_texture_res, SDL_PIXELFORMAT_ABGR8888);
        SDL_DestroyRenderer(root_gui_renderer);
        root_gui_renderer = SDL_CreateSoftwareRenderer(root_gui_surface);
        glBindTexture(GL_TEXTURE_2D, root_gui_gl_texture_0);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Use blurry texture mapping (replace GL_LINEAR with GL_NEAREST for blocky)
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, root_gui_surface->w, root_gui_surface->h, 0,  GL_RGBA, GL_UNSIGNED_BYTE, (void *)NULL);
        glBindTexture(GL_TEXTURE_2D, 0);
        //SDL_Log("GUI res:%" SDL_PRIu32, gui_texture_res);
    }

    if (touch_analog[2] <= 0) {
        touch_analog[2] = 1; // 1.5 (default)
    }
    if (touch_button[8] == true) {
        touch_analog[2] = 1 * GUI_RESOLUTION_SCALE;
    }
    if (touch_button[9] == true) {
        touch_analog[2] = 1.5 * GUI_RESOLUTION_SCALE;
    }
    if (touch_button[10] == true) {
        touch_analog[2] = 2 * GUI_RESOLUTION_SCALE;
    }
    if (touch_button[11] == true) {
        touch_analog[2] = 3 * GUI_RESOLUTION_SCALE;
    }
    if (touch_button[12] == true) {
        touch_analog[2] = 4 * GUI_RESOLUTION_SCALE;
    }
    float gui_render_scale = touch_analog[2];
    SDL_SetRenderScale(root_gui_renderer, gui_render_scale, gui_render_scale);
    uint16 actual_width = window_width;
    uint16 actual_height = window_width;
    window_width = (window_width*GUI_RESOLUTION_SCALE) / touch_analog[2];
    window_height = (window_height*GUI_RESOLUTION_SCALE) / touch_analog[2];

    SDL_SetRenderDrawColor(root_gui_renderer, 0, 0, 0, 0);
    SDL_RenderClear(root_gui_renderer);
    SDL_SetRenderDrawColor(root_gui_renderer, 255, 255, 255, 31);

    SDL_FRect rects_f[] = {
        //{0, 0, 128, 150}, // number & stats overlay
        {0, 0, 0, 0}, // number & stats overlay
        {80, window_height - 80 - 32, 32, 32}, // middle
        {32, window_height - 80 - 32, 32, 32}, // left
        {80, window_height - 128 - 32, 32, 32}, // top
        {128, window_height - 80 - 32, 32, 32}, // right
        {80, window_height - 32 - 32, 32, 32}, // bottom
        {176, window_height - 112 - 32, 32, 32}, // up
        {176, window_height - 48 - 32, 32, 32}, // down
        {window_width - 128 - 32, window_height - 128 - 32, 128, 128} // touchpad
    };
    for (int j = 0; j <= 7; j++) { // set buttons & levers & dials to down
        touch_button[j] = false;
        touch_analog[0] = 0;
        touch_analog[1] = 0;
    }
    for (int i = 9; i >= 0; i--) { // check if any fingers are activating buttons; first finger down (descending) priority
        bool finger_down = touch[i].finger.down;
        if (finger_down) {
            float finger_x = window_width * (touch[i].finger.x + touch[i].finger.dx);
            float finger_y = window_height * (touch[i].finger.y + touch[i].finger.dy);
            //SDL_Log("%" SDL_PRIu32 " - %.3f", i, finger_x);
            for (int j = 0; j <= 7; j++) {
                float rect_j[] = {rects_f[j+1].x, rects_f[j+1].y, rects_f[j+1].w, rects_f[j+1].h};
                bool is_finger_in_rect_j = coords_in_rectf(finger_x, finger_y, rect_j);
                if (is_finger_in_rect_j && finger_down) {
                    touch_button[j] = true;
                    by_finger[j] = i;
                    //SDL_Log("%" SDL_PRIu32 " - %.3f", touch_button[j], finger_x);
                }
            }
            //SDL_Log("%" SDL_PRIu32, touch_button[7]);
            if (touch_button[7] && i == by_finger[7]) { // touchpad
                touch_analog[0] = (finger_x - window_width + 96)/64;
                touch_analog[1] = (finger_y - window_height + 96)/64;
            }
        }
    }
    //SDL_Log("x%.3f y%.3f", touch_analog[0], touch_analog[1]);
    SDL_RenderFillRects(root_gui_renderer, rects_f, sizeof(rects_f)/sizeof(rects_f[0]));

    // top touch bar:
    float finger_x = window_width * (touch[0].finger.x + touch[0].finger.dx);
    float finger_y = window_height * (touch[0].finger.y + touch[0].finger.dy);
    for (int i = 0; i < 5; i++) {
        SDL_FRect rect9 = {window_width - 32 - 64 * i - 32, 32, 32, 32};
        float rect9t[] = {rect9.x, rect9.y, rect9.w, rect9.h};
        touch_button[8+i] = (touch[0].finger.down && coords_in_rectf(finger_x, finger_y, rect9t));
        SDL_RenderFillRect(root_gui_renderer, &rect9);
    }

    SDL_SetRenderDrawColor(root_gui_renderer, 255, 255, 255, 63);
    SDL_FRect rect8 = {window_width - 128 - 48 + 64*(touch_analog[0]+1), window_height - 128 - 48 + 64*(touch_analog[1]+1), 32, 32};
    SDL_RenderFillRect(root_gui_renderer, &rect8);
    SDL_SetRenderDrawColor(root_gui_renderer, 255, 255, 255, SDL_ALPHA_OPAQUE); // sets draw color to white, full alpha
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 10, "Cam Vel: 2^%d fm/s", cam_speed);
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 26, "Pan Vel:%" SDL_PRIs32, pan_sensitivity);
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 42, "%.2lf"  "x %.2lf" "y %.2lf" "z", (double) root_cam.x / SCALE, (double) root_cam.y / SCALE, (double) root_cam.z / SCALE);
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 58, "%.1lf"  "x %.1lf" "y %.1lf" "z", (double) root_cam.a, (double) root_cam.b, (double) root_cam.c);

    p2c.x = root_cam.x+1;
    p2c.y = root_cam.y+1;
    p2c.z = root_cam.z+1;

    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 74, "FPS : %d", (int) last_fps);
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 90, "Sim speed : %d / 1000", (int) last_tps);

    SDL_DateTime UTC_date_time;
    SDL_TimeToDateTime(9.46727995816e17 - 60e9 + ns_since_J2000, &UTC_date_time, false);
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 106, "%d-%d-%d", UTC_date_time.day, UTC_date_time.month, UTC_date_time.year );
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 124, "%d:%d:%d UTC", UTC_date_time.hour, UTC_date_time.minute, UTC_date_time.second);
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 140, "Timewarp (z) : %.1lfx", timewarp);
    SDL_RenderDebugTextFormat(root_gui_renderer, 10, 156, "Delta-v Spent (space) : %.1lfm/s", delta_v_spent);

    SDL_RenderPresent(root_gui_renderer); // put it all on the screen!

    window_width = actual_width;
    window_width = actual_height;

    gl_render_root_gui(root_window_width, root_window_height); // note
}

#endif
