#include <cstdint>
#include "protocol.h"
#include <cmath>

enum class ErrorStatus
{
    Success,
    NotEnoughData,
    BufferOverflow,
    InvalidMsgData,
};

using buffer_type = std::uint8_t *; 
// using const_buffer_type = const std::uint8_t *; 

class Message
{
public:
    ErrorStatus read(const buffer_type ptr) {
        return readImpl( ptr);
    }

    ErrorStatus write(buffer_type ptr) const {
        return writeImpl(ptr);
    }
    

protected:
    // Implements reading from the buffer functionality
    virtual ErrorStatus readImpl(const buffer_type ptr) = 0;

    // Implements writing to a buffer functionality
    virtual ErrorStatus writeImpl(buffer_type ptr) const = 0;
};

class CoordinateMessage : public Message
{
    friend int main (int argc, char *argv[]);
    float X_m;// X pos in meters
    float Y_m;

    using message_t = proto::coordinates_t;

protected:
    virtual ErrorStatus readImpl(const buffer_type ptr) override {
        const message_t * msg_ptr = reinterpret_cast<const message_t *>(ptr);
        X_m = msg_ptr->x_m * message_t::X_M_SCALE;
        Y_m = msg_ptr->y_m * message_t::Y_M_SCALE;
        return ErrorStatus::Success;
    }
    virtual ErrorStatus writeImpl(buffer_type ptr) const override {
        message_t * msg_ptr = reinterpret_cast< message_t *>(ptr);
        msg_ptr->x_m = std::round(X_m / message_t::X_M_SCALE);
        msg_ptr->y_m = std::round(Y_m / message_t::Y_M_SCALE);
        return ErrorStatus::Success;
    }
public:
    void setX (float value ) {
        X_m = value;
    }
    void setY (float value ) {
        Y_m = value;
    }

    float getX() const {return X_m;}
    float getY() const {return Y_m;}
};

class TempreatureMessage : public Message
{
    float temp_C;

protected:
    virtual ErrorStatus readImpl(const buffer_type ptr) override {return ErrorStatus::Success;};
    virtual ErrorStatus writeImpl(buffer_type ptr) const override {return ErrorStatus::Success;};
};


