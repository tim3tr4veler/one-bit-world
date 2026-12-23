# One-bit World

A side-view 2D open-world pixel game in one HTML file. Walk, drive, ride and fly between 66 cities, starting in New York, then take a rocket to the Moon and Mars.

**Version 2.0** ([what changed](CHANGELOG.md), [all versions](https://github.com/tim3tr4veler/one-bit-world/tags))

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

### New in 2.0

<p>
  <img src="pictures/singapore.png" width="32%" alt="The Supertrees in Singapore">
  <img src="pictures/copenhagen.png" width="32%" alt="Nyhavn in Copenhagen">
  <img src="pictures/cape-town.png" width="32%" alt="Bo-Kaap and Table Mountain in Cape Town">
</p>
<p>
  <img src="pictures/tbilisi-park.png" width="32%" alt="The park by the TV tower in Tbilisi">
  <img src="pictures/funicular.png" width="32%" alt="The funicular in Tbilisi">
  <img src="pictures/train.png" width="32%" alt="The night train from Tbilisi to Baku">
</p>
<p>
  <img src="pictures/vostochny.png" width="32%" alt="A Soyuz rocket at Vostochny at night">
  <img src="pictures/moon.png" width="32%" alt="Walking on the Moon">
  <img src="pictures/mars.png" width="32%" alt="A rover on Mars">
</p>

### Map, transport and airports

<p>
  <img src="pictures/map-places.png" width="32%" alt="The map of London with streets and landmarks">
  <img src="pictures/map-transport.png" width="32%" alt="The transport map of Warsaw">
  <img src="pictures/tram.png" width="32%" alt="Riding a tram in Warsaw">
</p>
<p>
  <img src="pictures/world-map.png" width="32%" alt="The world map with flights and railway lines">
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

- 66 cities. The 63 newer ones each have 12 named streets, 3 avenues, their own houses, landmarks and airport
- Trains between cities, with stations and night trains
- Taxis: drive one for money, or sit in the back and pick a place on the map
- Funiculars and cable cars in Tbilisi, Baku, Hong Kong, Istanbul, Lisbon, Cape Town and more
- Three spaceports (Wenchang, Vostochny, Cape Canaveral) with rockets to the Moon and Mars
- A world map with day and night, flights and railway lines
- Trams, buses, metro and ferries that follow their lines, with stops where you get on and off
- A map with two views, places and transport, and an arrow that shows which way you face
- Shops and homes to enter, small quests, seasons, day and night

## Eight kinds of picture in one

Switch with Left or Right on the start screen, or press **C** while playing: 1-bit, 2-bit, 3-bit, 4-bit, 8-bit, 16-bit, 32-bit and HD. The 1-bit and 16-bit versions fit small ESP32 screens. HD adds real light, rain, fog and reflections, and needs WebGL.

<img src="pictures/tokyo-32-bit.png" width="48%" alt="Tokyo at night in 32-bit color">

## Controls

| Key | Action |
|---|---|
| Arrows or WASD | Move |
| Space | Jump (on the map: zoom) |
| E or Enter | Use, talk, get on and off |
| Down, next to a taxi | Be driven somewhere |
| M | Map (Up and Down: places, transport, list of sights) |
| N | Day or night |
| R | Season |
| L | Locals speak their own language |
| C | Next kind of picture, 1-bit to HD |

The game saves in the browser.

## Credits

- Chinese, Japanese and Korean characters: [Fusion Pixel Font](https://github.com/TakWolf/fusion-pixel-font) by TakWolf, SIL Open Font License 1.1 (see `licenses/`)
- City maps: drawn by hand, simplified, after OpenStreetMap
- World map land shapes: [global-land-mask](https://github.com/toddkarin/global-land-mask) by Todd Karin, from the NOAA GLOBE elevation data
