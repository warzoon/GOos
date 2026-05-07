#include "acpi.h"
#include "ioports.h"

void acpi_shutdown() {
    outw(0xB004, 0x2000);
}