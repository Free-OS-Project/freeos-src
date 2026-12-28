// Installer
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

namespace installer {
void set_system_memory(std::uint64_t) {}
void set_boot_payload(const std::uint8_t*, std::size_t) {}
void run_graphical() {
    ui::init();
    ui::install_pointer();
    for (;;) {
        ui::screen(g_scr);
        ui::panel({40, 40, g_scr.w - 80, 120});
        ui::centered_text({40, 40, g_scr.w - 80, 120}, "Forix OS", ui::ACCENT, 4);
        ui::sync();
    }
}
}