#include <cstdint>   

namespace proto {
    struct __attribute__((packed)) header_t{
        std::uint8_t type;
    };

    struct __attribute__((packed)) coordinates_t : header_t {
        static constexpr float X_M_SCALE = 0.01;
        static constexpr float Y_M_SCALE = 0.01;
        std::int16_t x_m; // ЦМР 0.01
        std::int16_t y_m;        
    };

        struct __attribute__((packed)) tempreatures_t : header_t {
        std::int16_t temp_C;        
    };
} // namespace proto
