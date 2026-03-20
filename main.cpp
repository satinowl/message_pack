#include "messages.h"
#include <array>
#include <iostream>

int main (int argc, char *argv[]) {
    CoordinateMessage message;
    message.setX(0.6);
    message.setY(100.537);

    Message * msg_ptr = &message;

    std::array<std::uint8_t, 20> buffer;
    msg_ptr->write(buffer.data());

    CoordinateMessage other;
    Message * othermsg_ptr = &other;

    othermsg_ptr->read(buffer.data());


    std::cout << other.getX() << " " << other.getY() << std::endl;

    return 0 ;
}