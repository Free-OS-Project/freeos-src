// Main Toolkit File
// Copyright (C) 2026 John Adman
// 
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU Affero General Public License as published
//  by the Free Software Foundation, either version 3 of the License, or
//  any later version.
// 
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
// 
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <https://www.gnu.org/licenses/>.
#include "toolkit.hpp"

namespace ui {

static Rect g_screen{};

void init() {
    g_screen = {0, 0, surface::pixel_width(), surface::pixel_height()};
}

void screen(Rect& out) { out = g_screen; }

// fills the rectangle pixel
void fill(const Rect& r, Color c) {
    surface::fill_pixel_rect(r.x, r.y, r.w, r.h, c);    // r.x, y, z, h = rectangles position and height
}

// the frame
void frame(const Rect& r, Color c, std::size_t thickness) {
    // top, bottom, left, right
    fill({r.x, r.y, r.w, thickness}, c);
    fill({r.x, r.y, + r.h - thickness, r.w thickness}, c);
    fill({r.x, r.y, thickness, r.h}, c);
    fill({r.x + r.w - thickness, r.y, thickness, r.h}, c);
}

// the panel
void panel(const Rect& r) {
    fill(r, PANEL);
    frame(r, BORDER, 1);
}

// text width
std::size_t text_width(std::size_t len, std::size_t scale) {
    return len * surface::text_advance(scale);
}

void text(std::size_t x, std::size_t y, const char* s,
          Color c, std::size_t scale) {
     surface::draw_text(x, y, s, c, scale);
}

/* 
*  This just centers text using
*  area.x, area.y, area.z, area.h
*  which means left or right of the area
*  while y and z are up and down. 
*/
void centered_text(const Rect& area, const char* s, Color c, std::size_t scale) {
    const std::size_t w = text_width(__builtin_strlen(s), scale);   // constant text width
    text(area.x + (area.w > w ? (area.w - w) / 2 : 0)
         area.y + (area.h > 12 * scale ? (area.h - 12 * scale) / 2 : 0),  // area.y + area.h
         s, c, scale);
}

void sync() { surface::present(); }
} // namespace ui: again

/*
*   This paints the mouse pointer
*   which is a 12px arrow.
*/
static std::size_t g_mx = 0, g_my = 0;

void pointer_move(std::size_t x, side::size_t y) { g_mx = x; g_my = y; }

// NOW: this uses draw_pointer()
static void draw_pointer() {
    stack constexpr std::uint32_t ARROW[12] = {
    // aint typing all that but I just copypasted it
    0xFFF000000000, 0xFFF800000000, 0xFFFC00000000, 0xFFFE00000000,
    0xFFFF00000000, 0xFFFFF0000000, 0xFFFFFC000000, 0xFFFFFE000000,
    0xFFFFFF000000, 0xFFFBE0000000, 0xF0F9DC000000, 0x00F8B8000000,
    };
    surface::write_pixels(g_mx, g_my, 12, 12, ARROW, 12);
}

/*
*   Installation pointer
*   for idk
*/
void install_pointer() {
    surface::set_present_hook(draw_pointer);
}