#include "MagnetometerV3.h"

namespace IntroSatLib {

#ifndef ARDUINO
MagnetometerV3::MagnetometerV3(I2C_HandleTypeDef *hi2c, uint8_t address): BaseDevice(hi2c, address)
{
}
#else
MagnetometerV3::MagnetometerV3(TwoWire &hi2c, uint8_t address): BaseDevice(hi2c, address)
{
}
MagnetometerV3::MagnetometerV3(uint8_t address): BaseDevice(address)
{
}
#endif

MagnetometerV3::MagnetometerV3(const MagnetometerV3& other): BaseDevice(other), _x(other._x), _y(other._y), _z(other._z)
{
}
MagnetometerV3::MagnetometerV3(MagnetometerV3&& other): BaseDevice(other), _x(other._x), _y(other._y), _z(other._z)
{
}
MagnetometerV3& MagnetometerV3::operator=(const MagnetometerV3& other)
{
	if (this != &other)
	{
		this->BaseDevice::operator = (other);
		_x = other._x;
		_y = other._y;
		_z = other._z;
	}
	return *this;
}
MagnetometerV3& MagnetometerV3::operator=(MagnetometerV3&& other)
{
	if (this != &other)
	{
		this->BaseDevice::operator =(other);
		_x = other._x;
		_y = other._y;
		_z = other._z;
	}
	return *this;
}


uint8_t MagnetometerV3::Init()
{
	uint8_t id = 0;
	if (_i2c.read(RegisterMap::WHO_AM_I, &id, 1) != HAL_OK || id != 0x40)
		return 1;

	uint8_t config = 0x00; // Offset cancellation and low-pass filter disabled
	if (_i2c.write(RegisterMap::CFG_REG_B, &config, 1) != HAL_OK)
		return 1;

	config = 0x10; // Block data update, little-endian output
	if (_i2c.write(RegisterMap::CFG_REG_C, &config, 1) != HAL_OK)
		return 1;

	config = 0x8C; // Temperature compensation, 100 Hz, continuous mode
	return _i2c.write(RegisterMap::CFG_REG_A, &config, 1) == HAL_OK ? 0 : 1;
}

void MagnetometerV3::Read()
{
	uint8_t status = 0;
	if (_i2c.read(RegisterMap::STATUS_REG, &status, 1) == HAL_OK && (status & 0x08))
	{
		uint8_t buf[6];
		if (_i2c.read(RegisterMap::OUT_X_L, buf, sizeof(buf)) == HAL_OK)
		{
			_x = static_cast<int16_t>((uint16_t(buf[1]) << 8) | buf[0]);
			_y = static_cast<int16_t>((uint16_t(buf[3]) << 8) | buf[2]);
			_z = static_cast<int16_t>((uint16_t(buf[5]) << 8) | buf[4]);
		}
	}
}

int16_t MagnetometerV3::RawX()
{
	return _x;
}
int16_t MagnetometerV3::RawY()
{
	return _y;
}
int16_t MagnetometerV3::RawZ()
{
	return _z;
}

float MagnetometerV3::X()
{
	return _x * _gaussPerLsb;
}
float MagnetometerV3::Y()
{
	return _y * _gaussPerLsb;
}
float MagnetometerV3::Z()
{
	return _z * _gaussPerLsb;
}

#ifndef ARDUINO
Quaternion<float> MagnetometerV3::GetQuaternion()
{
	std::array<float, 3> buf;
	buf[0] = 0;
	buf[1] = 0;
	buf[2] = std::atan2(RawY(), RawX());
	return from_euler(buf);
}
#endif

MagnetometerV3::~MagnetometerV3() { }

} /* namespace IntroSatLib */
