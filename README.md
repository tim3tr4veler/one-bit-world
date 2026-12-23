# One-bit World

A side-view 2D open-world pixel game in one HTML file. Walk, drive, ride and fly between 38 cities, starting in New York.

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

### Map, transport and airports

<p>
  <img src="pictures/map-places.png" width="32%" alt="The map of London with streets and landmarks">
  <img src="pictures/map-transport.png" width="32%" alt="The transport map of Warsaw">
  <img src="pictures/tram.png" width="32%" alt="Riding a tram in Warsaw">
</p>
<p>
  <img src="pictures/airport-istanbul.png" width="32%" alt="Istanbul airport">
  <img src="pictures/airport-los-angeles.png" width="32%" alt="Los Angeles airport">
  <img src="pictures/airport-kyoto.png" width="32%" alt="Kyoto airport">
</p>

### The same cities in two colors

<p>
  <img src="pictures/new-york-two-colors.png" width="32%" alt="New York in two colors">
  <img src="pictures/baku-two-colors.png" width="32%" alt="Baku in two colors">
  <img src="pictures/tokyo-two-colors.png" width="32%" alt="Tokyo in two colors">
</p>

## What is in it

- 38 cities. The 35 newer ones each have 12 named streets, 3 avenues and their own airport
- Trams, buses, metro and ferries that follow their lines, with stops where you get on and off
- A map with two views, places and transport, and an arrow that shows which way you face
- Shops and homes to enter, small quests, seasons, day and night

## Three versions in one

Switch with Left or Right on the start screen, or press **C** while playing:

- **Two colors**: one bit per pixel
- **16-bit color**: RGB565, the format small ESP32 screens use
- **32-bit color**: true color at 320x256, with glow, reflections and shadows

The first two run at 160x128.

<img src="pictures/tokyo-32-bit.png" width="48%" alt="Tokyo at night in 32-bit color">

## Controls

| Key | Action |
|---|---|
| Arrows or WASD | Move |
| Space | Jump (on the map: zoom) |
| E or Enter | Use, talk, get on and off |
| M | Map (Up and Down: places, transport, list of sights) |
| N | Day or night |
| R | Season |
| L | Locals speak their own language |
| C | Two colors, 16-bit or 32-bit color |

The game saves in the browser.

## Credits

- Chinese, Japanese and Korean characters: [Fusion Pixel Font](https://github.com/TakWolf/fusion-pixel-font) by TakWolf, SIL Open Font License 1.1 (see `licenses/`)
- City maps: drawn by hand, simplified, after OpenStreetMap
- Globe land shapes: Natural Earth, public domain
