// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef LIGHT_CONFIG_H
#define LIGHT_CONFIG_H

#include <vector>

enum light_type_t {LIGHT_AMBIENT, LIGHT_DIFFUSE, LIGHT_SPECULAR};

// This version has been converted to deal with unsigned colors rather
// than float 0-1
class light_config_t
{
public:
	light_config_t ();
	light_config_t (light_config_t const &copy);
	void set_light_color (light_type_t type_,
			      unsigned r_, unsigned g_, unsigned b_, unsigned a_);
	void set_specular_exponent (float exp_);
	const unsigned *get_light_color (light_type_t type_);
	const float &get_specular_exponent ();
private:
	unsigned clamp (unsigned val);
	std::vector<unsigned> m_specular_light;
	std::vector<unsigned> m_diffuse_light;
	std::vector<unsigned> m_ambient_light;
	float m_specular_exponent;
};

#endif
