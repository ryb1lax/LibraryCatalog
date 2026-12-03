#include "MediaTypes.h"
#include <iomanip>
#include <ostream>

void DocumentarySeries::writeRecord(std::ostream& out) const {
    out << "season " << std::quoted(title()) << ' ' << std::to_string(year())
        << ' ' << std::to_string(episodes_) << ' ' << std::to_string(episodeMinutes_);
}

void Animation::writeRecord(std::ostream& out) const {
    out << "animated " << std::quoted(title()) << ' ' << std::to_string(year())
        << ' ' << std::quoted(technique_) << ' ' << std::to_string(minutes_);
}
