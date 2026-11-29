#include "Manipulators.h"

#include <iomanip>

namespace ReliefOps {
namespace Manip {

std::ostream& tableDivider(std::ostream& os) {  // [UNIT IV: Manipulator]
    os << '+' << std::string(TABLE_WIDTH - 2, '-') << "+\n";
    return os;
}

std::ostream& tableHeader(std::ostream& os) {  // [UNIT IV: Manipulator]
    os << tableDivider;
    os << column(7) << "ID" << column(26) << "Cargo Name" << column(18) << "Type"
       << column(9) << "Qty" << column(11) << "Unit kg" << column(12) << "Total kg"
       << "Priority" << '\n';
    os << tableDivider;
    return os;
}

ColumnWidth::ColumnWidth(int width) : width_(width) {}

int ColumnWidth::getWidth() const {
    return width_;
}

ColumnWidth column(int width) {
    return ColumnWidth(width);
}

std::ostream& operator<<(std::ostream& os, const ColumnWidth& manipulator) {
    // The width applies only to the next value written to the stream.
    os << std::left << std::setw(manipulator.getWidth());
    return os;
}

SectionTitle::SectionTitle(const std::string& text) : text_(text) {}

const std::string& SectionTitle::getText() const {
    return text_;
}

SectionTitle sectionTitle(const std::string& text) {
    return SectionTitle(text);
}

std::ostream& operator<<(std::ostream& os, const SectionTitle& manipulator) {
    const std::string line(TABLE_WIDTH, '=');
    os << '\n' << line << '\n' << "  " << manipulator.getText() << '\n' << line << '\n';
    return os;
}

}  // namespace Manip
}  // namespace ReliefOps
