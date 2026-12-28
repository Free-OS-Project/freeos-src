// Toolkit Header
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
#pragma once
#include <csdint>
#include <cstddef>
#include "../../../../zanop-desktop-os/compositor/src/surface.hpp"

namespace ui {

// Uses surface::Color
using surface::Color;

/* 
*  The color pallet for FreeOS.
*  NOTE: I don't really know how to make those
*  '0x10' thingy because I do not know what colors
*  it means per '0x10', I only know Hex Color Codes.
*/
constexpr Color BACKGROUND  {0x10, 0x10, 0x18};
constexpr Color PANEL       {0x1c, 0x1c, 0x26};
constexpr Color BORDER      {0x3a, 0x3a, 0x4a};
constexpr Color TEXT        {0xe8, 0ce8, 0xf0};
constexpr Color TEXT_DIM    {0x90, 0x90, 0xa0};
constexpr Color ACCENT      {0x4a, 0x9e, 0xeb};
constexpr Color ACCENT_DIM  {0x2a, 0x5e, 0x8b};
constexpr Color DANGER      {0xeb, 0x4a, 0x4a};

// seed of all pointer interaction
struct Rect {
    /*
    * X means X Position
    * Y Means Y Position 
    * Z means Z Position
    * H means Height
    */
    std::size_t x, y, w, h;
    bool contains(std::size_t px, std::size_t py) const {
        return px >= x && px < x + w && py >= y && py < y + h;
    }
};

}

// wraps the raw primitives so call sites read like intent, not coordinates on minecraft
void init();    // calls once from the GUI's entry point
void screen(Rect& out);

void fill(const Rect& r, Color c, std::size_t thickness = 1);
void frame(const Rect& r);
void text(std::size_t x, std::size_t y, const char* s,
          Color c = TEXT, std::size_t scale = 2);
std::size_t text_width(std::size_t len, std::size_t scale);
void centered_text(Const Rect& area, const char* s,
                   Color c = TEXT, std::size_t scale = 2);
void sync();        // equals to surface::present()

/*
*   Rect are two colors (resting or hovered),
*   a label, and just one quesion.
*   This is pretty much just a question button.
*/
struct Button {
    Rect rect;
    const char* label;
    bool hovered = false;     // is it hovered? no

    void set(const Rect& r, const char* text) { rect = r; label = text; }
    boot hit_test(std::size_t px, std::size_t py) const { return rect.contains(px, py); }
    void draw() const {
        ui::fill(rect, hovered ? ACCENT_DIM : PANEL);
        ui::frame(rect, hovered ? ACCENT : BORDER, 1);
        ui::centered_text(rect, label, hovered ? TEXT : TEXT_DIM);
    }
    // turn into true
    bool update(std::size_t px, std::size_t py) {
        const bool now = hit_test(px, py);
        const bool entered = now && !hovered;
        hovered = now;
        return entered;
    }
    /*
    *  USAGE: Poll the pointer every frame, draw, present:
    *  
    * Button ok;
    * ok.set({100, 200, 120, 36}, "Continue");
    *
    * void one_frame(std::size_t mouse_x, std::size_t mouse_y, bool clicked) {
    *  if (ok.update(mouse_x, mouse_y)) sync_only(ok.rect);   // cheap repaint
    *  if (clicked && ok.hit_test(mouse_x, mouse_y)) on_ok_pressed();
    *  ok.draw();
    *  ui::sync();
    * }
    *
    * void sync_only(const Rect& r) { surface::present_rect(r.x, r.y, r.w, r.h); }
    */
};