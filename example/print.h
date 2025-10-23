#ifndef PRINT_H_
#define PRINT_H_

#include <iosfwd>

#include "simulator.h"
#include "../var22.hpp"

namespace smo {
void PrintUsage(std::ostream& out);
void PrintHelp(std::ostream& out);
void PrintEvent(std::ostream& out, const smo::SpecialEvent& event);
void PrintReport(std::ostream& out, const Variant22Simulator& simulator);
void PrintGeneralReport(std::ostream& out, const Variant22Simulator& simulator);
void PrintSourceReport(std::ostream& out, const Variant22Simulator& simulator);
void PrintDeviceReport(std::ostream& out, const Variant22Simulator& simulator);
void PrintSourceCalendar(std::ostream& out, const Variant22Simulator& simulator);
void PrintDeviceCalendar(std::ostream& out, const Variant22Simulator& simulator);
void PrintFakeBuffer(std::ostream& out, const Variant22Simulator& simulator);
void PrintRealBuffer(std::ostream& out, const Variant22Simulator& simulator);
}  // namespace smo

#endif
