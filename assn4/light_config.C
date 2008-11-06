// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include "light_config.H"

light_config_t::light_config_t ()
{
	for (unsigned i = 0; i < 3; i++)
	{
		m_ambient_light.push_back (0);
		m_diffuse_light.push_back (255);
		m_specular_light.push_back (255);
	}
	m_ambient_light.push_back (255);
	m_diffuse_light.push_back (255);
	m_specular_light.push_back (255);
}

light_config_t::light_config_t (light_config_t const &copy)
{
	m_specular_light = copy.m_specular_light;
	m_diffuse_light = copy.m_diffuse_light;
	m_ambient_light = copy.m_ambient_light;
	m_specular_exponent = copy.m_specular_exponent;
}

void light_config_t::set_light_color (light_type_t type_,
				      unsigned r_, unsigned g_, unsigned b_, unsigned a_)
{
	switch (type_)
	{
	case LIGHT_AMBIENT:
		m_ambient_light.clear ();
		m_ambient_light.push_back (clamp (r_));
		m_ambient_light.push_back (clamp (g_));
		m_ambient_light.push_back (clamp (b_));
		m_ambient_light.push_back (clamp (a_));
		break;
	case LIGHT_DIFFUSE:
		m_diffuse_light.clear ();
		m_diffuse_light.push_back (clamp (r_));
		m_diffuse_light.push_back (clamp (g_));
		m_diffuse_light.push_back (clamp (b_));
		m_diffuse_light.push_back (clamp (a_));
		break;
	case LIGHT_SPECULAR:
		m_specular_light.clear ();
		m_specular_light.push_back (clamp (r_));
		m_specular_light.push_back (clamp (g_));
		m_specular_light.push_back (clamp (b_));
		m_specular_light.push_back (clamp (a_));
		break;
	default:
		break;
	}
}

void light_config_t::set_specular_exponent (float exp_)
{
	if (exp_ >= 0.0)
		m_specular_exponent = exp_;
}

const unsigned *light_config_t::get_light_color (light_type_t type_)
{
	switch (type_)
	{
	case LIGHT_AMBIENT:
		return &m_ambient_light[0];
		break;
	case LIGHT_DIFFUSE:
		return &m_diffuse_light[0];
		break;
	case LIGHT_SPECULAR:
		return &m_specular_light[0];
		break;
	default:
		return NULL;
		break;
	}
}

const float &light_config_t::get_specular_exponent ()
{
	return m_specular_exponent;
}

unsigned light_config_t::clamp (unsigned val)
{
	if (val > 255)
		return 255;
	return val;
}
