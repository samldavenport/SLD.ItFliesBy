# Renderer

The renderer (`IFB.Engine/src/renderer`, `eng-renderer.hpp`) draws the map, entity quads, particles, immediate quads and text, and the debug grid with OpenGL. It also sets up the OpenGL context and ImGui.

## How Drawing Works

The game doesn't draw directly. Each frame it tells the renderer **what** to draw, and the renderer draws it all at once at the end of the frame.

| Call | What it adds |
| --- | --- |
| `eng_map_render(h_map)` | Sets the map to draw. The map stays set until it's changed. |
| `eng_entity_render(id)` | Adds the entity's quad, if it has every component in `ENTITY_ARCHETYPE_SPRITE` (see [Quads](quads.md#quad-entities)). Also adds its particle emitter, if it has one. |

The map handle is kept on the renderer. `eng_entity_render` doesn't give the renderer anything: it marks the entity as drawn this frame (`entity_set_drawn`). Marking an entity twice does nothing. The marks are cleared after each draw (`entity_clear_drawn` in the [frame loop](architecture.md#frame-loop)), so entities have to be rendered again every frame, but the map stays set.

The quads and particles are built when the frame is drawn, not when `eng_entity_render` is called, so they use the positions after physics and the particle update. On frames that don't render, nothing is cleared, so nothing is drawn twice.

The game can also draw quads and text that aren't entities, like a dialog box or a HUD, with the `eng_draw_*` functions. See [Immediate Drawing](#immediate-drawing). The game's buttons, checkboxes, sliders, and drop downs are built on it, see [In-Game UI](ui.md).

## Frame

`renderer_draw_buffers` runs from the [frame loop](architecture.md#frame-loop) on frames that render, after physics and particles have updated:

| Order | Step | Description |
| --- | --- | --- |
| 1 | Sync parallax | Load the parallax layers if the [scene parallax](scenes.md#parallax) to draw has changed. |
| 2 | Fill buffers | Pack the map's tiles into the tile buffer. Then the quad code writes the marked entities' quads into the quad vertex buffer, and the particle code writes their particles into what's left. Each returns how many bytes it wrote. |
| 3 | Parallax | Draw the parallax backdrop behind the map, if there's a map and a parallax. |
| 4 | Tiles | Draw the map with the tile shader. |
| 5 | Grid | Draw the debug grid, if it's visible. |
| 6 | Quads | Draw entity quads, then particles, with the quad shader. |
| 7 | World immediate quads | Draw the [world layer](#immediate-drawing) with the quad shader and the camera. |
| 8 | Screen immediate quads | Draw the [screen layer](#immediate-drawing) over everything, with an orthographic projection. |
| 9 | Particle view | Draw the offscreen [particle view](particles.md#particle-view), if it was requested this frame. |
| 10 | Map view | Draw the offscreen [map view](#map-view), if it was requested this frame. |

After that, the engine clears the entities' drawn marks and calls the GUI render callback, so ImGui draws on top of everything, and presents the frame.

## Depth

The renderer mostly uses draw order instead of the depth buffer:

- **Map tiles** get a real depth test, because walls stand up off the floor and have to hide each other.
- **The grid** is tested against the map's depth, so walls hide it.
- **Quads** always pass the depth test. They're sorted back to front by distance from the camera before they're drawn, so nearer quads cover farther ones. The sort is a radix sort on the depths (see [Quads](quads.md#building-the-vertex-buffer)).
- **Particles** are drawn after the quads, so they're always on top.
- **Immediate quads** aren't sorted. Each layer draws in the order the quads were pushed, so later ones are on top. The world layer draws after the particles, and the screen layer draws last.

## Quads

Entity quads (`src/quads/quad.cpp`, `eng-quad.hpp`) are built on the CPU every frame:

- A quad is centered on its entity's position and sized by its `cmpnt_quad`.
- It tilts toward the camera's pitch, but its horizontal axis stays locked to world x, so turning the camera left or right doesn't rotate it.
- It pivots around its bottom edge, so its base stays on the ground and only the top tilts.
- If the entity's sprite is found, the quad samples that sprite's rectangle in its own atlas, tinted by the entity's color. Otherwise it's drawn in the entity's color.

The quad buffer is sized in bytes by `IFB_CONFIG_QUAD_RENDER_BUFFER_SIZE`, and particles share it. The renderer doesn't count entities, it only hands out the space that's left. See [Quads](quads.md#capacity) for details.

## Immediate Drawing

Immediate drawing (`renderer-immediate.cpp`, `eng-draw.cpp`) is for things that aren't entities and only need to be drawn, like a dialog box, a HUD, or a marker in the world. The game pushes quads during its callback, and they're drawn that frame. Nothing is kept: to keep something on screen, push it every frame.

There are two layers:

| Layer | Coordinates | Drawn |
| --- | --- | --- |
| **Screen** | Screen pixels. `(0, 0)` is the top left and y goes down. | Last, over everything else in the window. ImGui still draws on top of it. |
| **World** | World units, placed with a `mat4`. | With the camera, after the entity quads and particles. |

Both layers draw with the [quad shader](quads.md#color-and-sprites), so a quad can be a solid color, a sprite from the **active atlas**, or a glyph from the **active font**, and they can be mixed in any order. Each layer is `IFB_CONFIG_QUAD_RENDER_BUFFER_SIZE` bytes, the same as the quad buffer (1024 quads). A push that doesn't fit returns `false` and draws nothing.

The game callback runs once per simulation step, which can be zero, one, or several times in a frame (see [Frame Loop](architecture.md#frame-loop)). The layers are cleared before each run, and the frame draws what the last run pushed, even if that run was in an earlier frame. Only quads pushed from the game callback are drawn. Anything pushed from the GUI render callback is cleared before the next draw.

### Screen Size

By default one screen pixel is one window pixel. `eng_draw_set_screen_size(width, height)` lays the screen layer out at a fixed size instead, and stretches it to fill the window, so a pixel art UI can be laid out at something like 320 × 180 no matter how big the window is. `eng_draw_set_screen_size(0, 0)` goes back to the window's size, and `eng_draw_get_screen_size` returns the size in use.

The stretch isn't held to whole multiples or to the screen's aspect ratio, so pick a size with the window's aspect ratio to keep pixels square.

### Functions

| Function | Description |
| --- | --- |
| `eng_draw_rect_screen(dst, color)` | A solid rectangle |
| `eng_draw_sprite_screen(dst, h_atlas, i_sprite, tint)` | A whole sprite, stretched to `dst` |
| `eng_draw_sprite_region_screen(dst, h_atlas, i_sprite, region, tint)` | Part of a sprite. `region` is in the sprite's own pixels from its top left, for things like nine slice borders. |
| `eng_draw_text_screen(fnt, str, len, pos, color)` | Text, see [Text](#text) |
| `eng_draw_rect_world(xform, color)` | A solid 1 × 1 quad on the xy plane, centered on the origin and placed by `xform` |
| `eng_draw_sprite_world(xform, h_atlas, i_sprite, tint)` | The same quad with a sprite |
| `eng_draw_set_screen_size` / `_get_screen_size` | See [Screen Size](#screen-size) |

Rectangles are `rect` (`ifb.hpp`): `x` and `y` are the top left, then the width and height. A sprite draw returns `false` and draws nothing if `h_atlas` isn't the active atlas, since immediate sprites only sample the active one.

```cpp
// a box along the bottom of a 320 x 180 screen
eng_draw_set_screen_size(320, 180);

const rect box = { 8.0f, 124.0f, 304.0f, 48.0f };
eng_draw_rect_screen(box, color_rgba_f32(0x202030FF));
eng_draw_text_screen(fnt, "Hello!", 6, { box.x + 8.0f, box.y + 6.0f }, color_rgba_f32(0xFFFFFFFF));
```

### Text

Text is drawn one quad per glyph, from the font's atlas. The font has to be on the GPU and active first (see [Fonts](#fonts)), or `eng_draw_text_screen` returns `false`.

- `pos` is the **top left of the first line**. The first baseline is the font's `ascent` below it.
- `len` is how many characters of `str` to draw, so a typewriter effect is drawing the same string with a growing `len`.
- A newline moves down by the font's `line_height` and back to `pos.x`.
- Characters the font doesn't have are skipped. Spaces only move the pen.
- Kerning is applied between neighboring characters.
- Pixel fonts (baked without oversampling) are snapped to whole screen pixels so they stay sharp.

Layout is done separately, and doesn't need the font on the GPU:

| Function | Description |
| --- | --- |
| `eng_font_measure_text(fnt, str, len)` | The width of the widest line |
| `eng_font_wrap_text(fnt, str, len, max_width, lines, line_capacity)` | Breaks the text into lines no wider than `max_width`. Returns how many lines it needs, and writes the first `line_capacity` of them. |

Each wrapped line is a `font_line` (`ifb.hpp`): a range of the original string (`start`, `length`) and its width. Lines break at spaces when they can and always at newlines. A word wider than `max_width` is broken where it runs out of room. The spaces a line breaks on aren't part of either line.

Wrap the whole text before revealing any of it. If text is wrapped as it's revealed, a long word starts at the end of one line and then jumps to the next when it no longer fits.

```cpp
font_line lines[8];
const u32 line_count = eng_font_wrap_text(fnt, msg, msg_len, box.width - 16.0f, lines, 8);

vec2 pen = { box.x + 8.0f, box.y + 6.0f };
for (u32 i = 0; i < line_count && i < 8; ++i) {
    eng_draw_text_screen(fnt, &msg[lines[i].start], lines[i].length, pen, color_rgba_f32(0xFFFFFFFF));
    pen.y += fnt->line_height;
}
```

## Fonts

Fonts are uploaded to the GPU separately from loading them, since a font is a blob on the game's own arena (see [Font Atlases](assets.md#font-atlases)):

```cpp
font* fnt = eng_font_atlas_load_to_arena("UI-FONT", h_arena);
eng_font_upload(fnt);
eng_font_set_active(fnt);
```

| Function | Description |
| --- | --- |
| `eng_font_upload` | Put the font's atlas on the GPU. Uploading it again does nothing. `false` if every slot is taken. |
| `eng_font_release` | Take it off the GPU. If it was active, no font is active afterwards. |
| `eng_font_set_active` | The font text draws with. `false` if it isn't uploaded. |
| `eng_font_get_active` | The active font, `NULL` for none |

The renderer has `RENDERER_FONT_CAPACITY` (4) font slots, and finds fonts by their address. Release a font before the arena it's on is freed or reset, or a later font at the same address will be mistaken for it.

The atlas is uploaded as a single red channel texture, one coverage byte per pixel, so nothing is converted or copied first. Fonts baked without oversampling (pixel fonts) are filtered nearest, so they stay sharp when the screen layer is stretched. Oversampled fonts are filtered linearly.

Only one font is active at a time, the same as sprite atlases, so all the text in a frame uses one font.

## Parallax

The parallax backdrop is three image layers (back, mid, front) drawn on one quad that stands just behind the far edge of the map, with the parallax shader. Each layer scrolls at its own speed as the camera moves sideways, so the back layer looks farthest away. It's drawn first, so the map and everything else draws over it. Layer speeds, sizes, and the backdrop's depth are constants at the top of `renderer-parallax.cpp`.

The parallax belongs to a scene. `eng_parallax_set` sets it on the bound scene, and the renderer draws the one from the highest rendering scene that has one. See [Scenes](scenes.md#parallax).

## Map Tiles

The map is drawn with `assets/shaders/tile-vert.glsl` and `tile-frag.glsl`. Each tile is sent as a packed `map_tile` value plus its sprite rectangle, and the vertex shader builds the quad from the tile's index and the map's origin, columns, and tile size. Walls are stood up on their edges. See [Maps](maps.md#rendering).

## Sprite Atlases

Sprite atlases are uploaded to the GPU as textures when they're loaded (`eng_sprite_atlas_load`) and released when they're unloaded. The renderer has `IFB_CONFIG_SPRITE_TABLE_CAPACITY` (4) atlas texture slots, the same as the number of atlases the sprite manager can have loaded.

Each atlas slot has its own texture slot, starting at `RENDER_GL_TEXTURE_SLOT_SPRITE_ATLAS_FIRST` (4), and all of them are bound when the map and quads are drawn. So entities and map chunks can use sprites from any loaded atlas, and they're still sorted and drawn together. Each quad vertex and map tile carries its atlas's index (`renderer_get_sprite_atlas_index`), and the shaders pick the sampler with it. The shaders have 4 samplers written out, so they have to change if `IFB_CONFIG_SPRITE_TABLE_CAPACITY` does.

[Immediate drawing](#immediate-drawing) only draws from the **active** atlas, and there's one at a time. `eng_sprite_atlas_get_active` returns it, and `eng_sprite_atlas_get_texture` returns an atlas's OpenGL texture, for showing its sprites in the GUI:

```cpp
hnd_sprite_atlas h_atlas = eng_sprite_atlas_load("CORE-SPRITES");
eng_sprite_atlas_set_active(h_atlas);
```

The game sets `CORE-SPRITES` as the active atlas at startup (`game-context.cpp`).

## Camera

The camera is a look-at camera defined by an origin and a target:

| Function | Description |
| --- | --- |
| `eng_camera_get_origin` / `_set_origin` | Where the camera is |
| `eng_camera_get_target` / `_set_target` | The point the camera looks at |
| `eng_camera_get_fov` / `_set_fov` | Vertical field of view |
| `eng_camera_get_xform` | The view matrix |

The projection is a perspective projection with a 30° vertical field of view, a near plane of `0.01`, and a far plane of `100`, using the window's aspect ratio (see [Projection](#projection) for a quirk in it). The game moves the camera to follow the player (`game_player_rig_update_camera`). It moves it by how far the player moved, so anything else that moves the game's camera stays moved.

### Free Camera

The free camera is a second camera for tools. While it's on, the window is drawn with it instead of the game's camera, but the game keeps moving its own camera underneath, so turning it off goes straight back to the game view.

| Function | Description |
| --- | --- |
| `eng_camera_free_set_enabled` / `_is_enabled` | Turn it on or off. Turning it on starts it where the game's camera is, with the game's fov. |
| `eng_camera_free_reset` | Put it back where the game's camera is, with the game's fov. It stays on. |
| `eng_camera_free_get_origin` / `_set_origin`, `_get_target` / `_set_target` | Where it is and what it looks at |
| `eng_camera_free_get_fov` / `_set_fov` | Its vertical field of view, in degrees. Setting it does nothing while it's off. |
| `eng_camera_free_get_xform` | Its view matrix |

The viewport has one fov, so while the free camera is on, the viewport has the free camera's and the game's is kept aside: `eng_camera_get_fov` and `eng_camera_set_fov` still read and write the game's. `eng_camera_get_origin`, `_get_target` and `_get_xform` are always the game's camera. `eng_camera_get_view_proj` is what the window is drawn with, so it's the free camera's while it's on. The billboarded quads and particles face whichever camera is drawn.

**Engine > Renderer > Camera** in the GUI (`gui-renderer-camera.cpp`) controls it:

- **Free Camera** turns it on. Closing the window turns it off.
- **Reset to Game View** puts it back where the game's camera is.
- Over the game (not over a window): **right-drag** orbits around the target, **middle-drag** or **shift + right-drag** pans so the target stays under the mouse, and the **wheel** zooms toward the target.
- The window also has the target, yaw, pitch, distance and fov as fields. **Keep Framing** moves the camera along the line to the target when the fov changes, so the target stays the same size on screen.
- **Camera Vectors** and **View Matrix** show the camera that's being drawn.

If the whole GUI is hidden while the free camera is on, it stays on.

### Projection

`renderer_viewport_get_xform` starts from `mat4_identity()` and doesn't zero `r3c3`, so a point's `w` is its depth in front of the camera **plus one**. Everything is drawn as if it were one unit farther away than it is, which makes nearby things noticeably smaller than a 30° field of view would. The game's camera distances are tuned with this in place, so fixing it would change how the game looks. Anything that maps between the screen and the world has to use the actual matrix, not the field of view.

## Shaders

Shaders are loaded from the working directory at startup. CMake copies `assets/shaders/*.glsl` next to the executable.

| Shader | Files | Draws |
| --- | --- | --- |
| Tile | `tile-vert.glsl`, `tile-frag.glsl` | Map floor tiles and walls. Every loaded atlas is in texture slots 4 to 7. |
| Quad | `quad-shader-vertex.glsl`, `quad-shader-fragment.glsl` | Entity quads, particles, and immediate quads and text. The active atlas is in texture slot 0, the active font in slot 1, and every loaded atlas in slots 4 to 7. |
| Parallax | `parallax-vert.glsl`, `parallax-frag.glsl` | The parallax backdrop |
| Grid | `grid-vert.glsl`, `grid-frag.glsl` | The debug grid |
| Direction gizmo | `direction-gizmo-shader-vert.glsl`, `direction-gizmo-shader-frag.glsl` | An axis gizmo. It's set up at startup, but its draw call is currently commented out. |

## Map View

The map view (`renderer-map-view.cpp`) is an offscreen render of one map, with its own camera, for tools like the [map builder](maps.md#map-builder). It works like the particle view: a framebuffer with a color texture and a depth buffer, drawn only on frames it's requested, and shown in the GUI with `ImGui::Image`.

It draws with the same tile shader, atlases, and projection as the game, so a map looks the way it does in the game. It packs its map into the same tile buffer the game's map uses, so it draws after the game's map, which is packed again next frame.

| Function | Description |
| --- | --- |
| `eng_map_view_request(h_map, width, height)` | Draw the map into the view at the end of this frame, resizing the texture if needed |
| `eng_map_view_get_texture` | The view's OpenGL texture. It's drawn upside down, so show it with the UVs flipped, `(0, 1)` to `(1, 0)`. |
| `eng_map_view_get_camera` / `_set_camera` | The view camera's origin and target |
| `eng_map_view_get_xform` | The view projection for the size the view was last drawn at, for projecting world points into the view |
| `eng_map_view_set_grid_visible` | Draw the debug grid in the view |

To find what's under a point in the view, solve with the view projection itself rather than building a ray from the camera's field of view, because the projection isn't a textbook one (see [Projection](#projection)). A point lands on a spot in the view when it's on two planes that come straight from the matrix's rows, so intersecting those with the plane you're picking on gives the point. `xform_viewport_to_plane` in SLD.Math does this, without inverting the matrix, and `xform_world_to_viewport` goes the other way. The map builder picks floor tiles with them in `map_builder_screen_to_floor`. See the [SLD.Math README](../SLD.Math/README.md#screen-space) for how it works.

## Other Features

| Function | Description |
| --- | --- |
| `eng_renderer_is_grid_visible` / `_set_grid_visible` | Toggle the debug grid |
| `eng_particle_view_request` | Draw the offscreen particle view this frame (see [Particles](particles.md#particle-view)) |
| `eng_map_view_request` | Draw the offscreen map view this frame (see [Map View](#map-view)) |

The renderer also has `RENDERER_ASSET_PREVIEW_COUNT` (5) textures, one for each GUI window that previews assets.

## Memory

The renderer allocates its CPU-side buffers, including the two immediate layers, from the `rendering` reservation in the memory map. The OpenGL buffers are created at startup at the same size as the CPU buffers, so nothing is resized while running.

## Stats

`eng_renderer_get_stats` fills an `eng_renderer_stats` with a snapshot of the renderer, for tools:

| Field | What it has |
| --- | --- |
| `buffers` | The quad, tile, immediate world, immediate screen, and particle view buffers, indexed by `eng_renderer_buffer_e`. Each has the bytes the last drawn frame used, the peak, the capacity, and the size of one quad or tile. |
| `quads_entities`, `quads_particles` | How the last frame split the quad buffer between entity quads and particles. |
| `memory` | How much of the renderer's stack is used. The buffers and shaders come from it at startup. |
| `viewport`, `screen`, `particle_view`, `map_view` | Their sizes, and the field of view in radians. |
| `map`, `sprite_atlases`, `fonts` | The map that's set, and how many atlases and fonts are on the GPU out of how many fit. |

The buffer sizes are recorded while `renderer_draw_buffers` runs: the tile and quad sizes right after they're filled, because the map view refills the tile buffer later, and the immediate layers at the end, before the next frame clears them. The peaks are the most each buffer has held since startup, or since `eng_renderer_reset_stats_peaks`.

**Engine > Renderer > Stats** in the GUI (`gui-engine-renderer.cpp`) shows them, with a plot of the quad buffer over the last 10 seconds that splits it into entity quads and particles. **Engine > Renderer** also has the camera window and the grid toggle.
