#ifndef ERLHUB_MANIPULATORS_H
#define ERLHUB_MANIPULATORS_H

#include <ostream>
#include <string>

/*
 * [UNIT IV: User-Defined I/O Manipulators]
 *
 * A manipulator is something we can put in a "<<" chain to change or add to
 * the output, like std::endl or std::setw.
 *
 *   std::cout << tableDivider;                  // no-argument manipulator
 *   std::cout << tableHeader;                   // no-argument manipulator
 *   std::cout << column(10) << "ID";            // parameterized manipulator
 *   std::cout << sectionTitle("UNIT I");        // parameterized manipulator
 */
namespace ReliefOps {
namespace Manip {

const int TABLE_WIDTH = 92;

// [UNIT IV: No-argument Manipulator] Prints a horizontal line.
std::ostream& tableDivider(std::ostream& os);

// [UNIT IV: No-argument Manipulator] Prints the heading row of a cargo manifest table.
std::ostream& tableHeader(std::ostream& os);

// [UNIT IV: Parameterized Manipulator Class] Sets the width of the next column.
class ColumnWidth {
public:
    explicit ColumnWidth(int width);
    int getWidth() const;

private:
    int width_;
};

ColumnWidth column(int width);
std::ostream& operator<<(std::ostream& os, const ColumnWidth& manipulator);

// [UNIT IV: Parameterized Manipulator Class] Prints a boxed section title.
class SectionTitle {
public:
    explicit SectionTitle(const std::string& text);
    const std::string& getText() const;

private:
    std::string text_;
};

SectionTitle sectionTitle(const std::string& text);
std::ostream& operator<<(std::ostream& os, const SectionTitle& manipulator);

}  // namespace Manip
}  // namespace ReliefOps

#endif  // ERLHUB_MANIPULATORS_H
