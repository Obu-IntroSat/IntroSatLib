#ifndef MAGNETOMETER_V3_H_
#define MAGNETOMETER_V3_H_

#include "I2CDevice.h"
#include "BaseDevice.h"
#ifndef ARDUINO
#include "Quaternion/Quaternion.h"
#endif
#include <cmath>
#include <array>

namespace IntroSatLib
{

	class MagnetometerV3 : public BaseDevice
	{
	private:
		static const uint8_t BASE_ADDRESS = 0x1E;
		static constexpr float _gaussPerLsb = 0.0015f;

		enum RegisterMap
		{
			WHO_AM_I = 0x4F,
			CFG_REG_A = 0x60,
			CFG_REG_B,
			CFG_REG_C,
			STATUS_REG,
			OUT_X_L,
			OUT_X_H,
			OUT_Y_L,
			OUT_Y_H,
			OUT_Z_L,
			OUT_Z_H,
		};

		int16_t _x = 0;
		int16_t _y = 0;
		int16_t _z = 0;


	public:

#ifndef ARDUINO
		MagnetometerV3(I2C_HandleTypeDef *hi2c, uint8_t address = BASE_ADDRESS);
#else
		MagnetometerV3(TwoWire &hi2c, uint8_t address = BASE_ADDRESS);
		MagnetometerV3(uint8_t address = BASE_ADDRESS);
#endif

		MagnetometerV3(const MagnetometerV3 &other);
		MagnetometerV3 &operator=(const MagnetometerV3 &other);
		MagnetometerV3(MagnetometerV3 &&other);
		MagnetometerV3 &operator=(MagnetometerV3 &&other);

		uint8_t Init() override;

		void Read();

		int16_t RawX();
		int16_t RawY();
		int16_t RawZ();

		float X();
		float Y();
		float Z();
#ifndef ARDUINO	
		Quaternion<float> GetQuaternion();
#endif

		~MagnetometerV3() override;
	};

} /* namespace IntroSatLib */

#endif /* MAGNETOMETER_V3_H_ */
