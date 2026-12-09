/*
Telegram Desktop mod; see MOD.md and the upstream LEGAL file.
*/
#pragma once

#include <QtCore/QString>

#include <vector>

namespace Mod {

[[nodiscard]] QString ExperimentalCategoryTitle();
[[nodiscard]] std::vector<const char*> ExperimentalOptionIds();

} // namespace Mod
