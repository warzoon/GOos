#ifndef IOPORTS_H
#define IOPORTS_H

extern "C" {
    unsigned char inb(unsigned short port);
    void outb(unsigned short port, unsigned char data);
    void outw(unsigned short port, unsigned short data);
}

#endif