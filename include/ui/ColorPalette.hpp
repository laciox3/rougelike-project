#pragma once

#include <SFML/Graphics/Color.hpp>

namespace Palette {
// Background & UI surfaces
inline const sf::Color Void{0, 0, 0};
inline const sf::Color PanelBg{0, 0, 0};
inline const sf::Color Border{255, 255, 255};
inline const sf::Color BorderMuted{65, 65, 65};

// Text
inline const sf::Color TextPrimary{255, 255, 255};
inline const sf::Color TextMuted{135, 135, 135};

// Room tiles
inline const sf::Color TileOutline{0, 0, 0};
inline const sf::Color Floor{42, 47, 62};
inline const sf::Color Wall{24, 28, 38};
inline const sf::Color Door{108, 72, 48};
inline const sf::Color DangerZone{98, 40, 48};
inline const sf::Color SpikeTrap{68, 50, 86};

// World entities
inline const sf::Color Enemy{198, 66, 78};
inline const sf::Color EnemySight{198, 58, 74, 82};
inline const sf::Color ChestClosed{196, 146, 52};
inline const sf::Color ChestOpened{66, 58, 54};

// Status bars & alerts
inline const sf::Color BarBg{34, 38, 50};
inline const sf::Color HpHigh{74, 178, 104};
inline const sf::Color HpMid{224, 184, 62};
inline const sf::Color HpLow{198, 58, 68};
inline const sf::Color ExpFill{255, 255, 255};
inline const sf::Color DangerText{198, 58, 68};
} // namespace Palette
