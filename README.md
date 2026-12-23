# One-bit World

A side-view 2D open-world pixel game in one HTML file. Walk, drive and fly between 38 cities, starting in New York.

Open `index.html` in a browser to play. There is nothing to install or build.

## Pictures

### New York

<p>
  <img src="pictures/new-york-1.png" width="32%" alt="The Statue of Liberty from Battery Place">
  <img src="pictures/new-york-2.png" width="32%" alt="The Flatiron Building">
  <img src="pictures/new-york-3.png" width="32%" alt="Bow Bridge in Central Park">
</p>

### Baku

<p>
  <img src="pictures/baku-1.png" width="32%" alt="The Carpet Museum and the Flame Towers">
  <img src="pictures/baku-2.png" width="32%" alt="The Flame Towers at night from the Bulvar">
  <img src="pictures/baku-3.png" width="32%" alt="Maiden Tower in the Old City">
</p>

### Tokyo

<p>
  <img src="pictures/tokyo-1.png" width="32%" alt="Tokyo Tower">
  <img src="pictures/tokyo-2.png" width="32%" alt="Senso-ji with Mount Fuji behind">
  <img src="pictures/tokyo-3.png" width="32%" alt="The five-story pagoda at night">
</p>

### The same cities in two colors

<p>
  <img src="pictures/new-york-two-colors.png" width="32%" alt="New York in two colors">
  <img src="pictures/baku-two-colors.png" width="32%" alt="Baku in two colors">
  <img src="pictures/tokyo-two-colors.png" width="32%" alt="Tokyo in two colors">
</p>

## Two versions in one

Switch with Left or Right on the start screen, or press **C** while playing:

- **Two colors**: one bit per pixel
- **16-bit color**: RGB565, the format small ESP32 screens use

The game screen is 160x128 in both.

## Controls

| Key | Action |
|---|---|
| Arrows or WASD | Move |
| Space | Jump (on the map: zoom) |
| E or Enter | Use, talk |
| M | Map |
| N | Day or night |
| R | Season |
| L | Locals speak their own language |
| C | Two colors or 16-bit color |

The game saves in the browser.

## Credits

- Chinese, Japanese and Korean characters: [Fusion Pixel Font](https://github.com/TakWolf/fusion-pixel-font) by TakWolf, SIL Open Font License 1.1 (see `licenses/`)
- Globe land shapes: Natural Earth, public domain
