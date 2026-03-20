#include "messages.h"
#include <array>
#include <iostream>
#include <iomanip>

int main (int argc, char *argv[]) {
    CoordinateMessage message;
    constexpr float value = 0.6;
    message.setX(0.6);
    if(message.X_m != 0.6f ){
        std::cerr << "Failed to set X in CoordinateMessage" << std::endl;
    }
    
    message.setY(100.537);

    Message * msg_ptr = &message;

    std::array<std::uint8_t, 20> buffer;
    msg_ptr->write(buffer.data());

    CoordinateMessage other;
    Message * othermsg_ptr = &other;

    othermsg_ptr->read(buffer.data());

    if(std::fabs( other.getX() -  message.getX() )  > proto::coordinates_t::X_M_SCALE){
        std::cerr << "Failed to compare X in CoordinateMessage" << std::endl;
    }

    if(std::fabs( other.getY() -  message.getY() )  > proto::coordinates_t::Y_M_SCALE) {
        std::cerr << "Failed to compare Y in CoordinateMessage" << std::endl;
    }

    std::cout << std::setprecision(20) << other.getX() << " " << other.getY() << std::endl;

    return 0 ;
}