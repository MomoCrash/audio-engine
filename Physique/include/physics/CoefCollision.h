#pragma once

struct CoefRestitution
{
	enum Element {
		Acier,
		Beton,
		Bois,
		Caoutchouc,
		Verre,
		Plastique,
		Eau,

		COUNT,
	};

	static float GetCoef(Element obj1, Element obj2) { return m_values[obj1][obj2]; }

private:
	static constexpr float m_values[Element::COUNT][Element::COUNT] = {
		// Acier	  : 
		// Acier, Beton, Bois , Caoutchouc, Verre, Plastique, Eau
		 { 0.90f, 0.70f, 0.60f, 0.70f     , 0.60f, 0.70f    , 0.05f},
		 // Beton	  :
		 // Acier, Beton, Bois , Caoutchouc, Verre, Plastique, Eau
		 {  0.70f, 0.75f, 0.70f, 0.80f     , 0.55f, 0.65f    , 0.05f},
		 // Bois		  : 
		 // Acier, Beton, Bois, Caoutchouc, Verre, Plastique, Eau
		 {  0.60f, 0.70f,0.40f, 0.55f     , 0.50f, 0.50f    , 0.1f},
		 // Caoutchouc : 
		 // Acier, Beton, Bois, Caoutchouc, Verre, Plastique, Eau
		 {  0.70f, 0.80f, 0.55f, 0.30f     , 0.40f, 0.50f    , 0.2f},
		 // Verre	  :
		 // Acier, Beton, Bois, Caoutchouc, Verre, Plastique, Eau
		 {  0.60f, 0.55f, 0.50f, 0.40f     , 0.95f, 0.50f    , 0.025f},
		 // Plastique  : 
		 // Acier, Beton, Bois, Caoutchouc, Verre, Plastique, Eau
		 {  0.70f, 0.65f, 0.50f, 0.50f     , 0.50f, 0.60f    , 0.25f},
		 // Eau		  : 
		 // Acier, Beton, Bois, Caoutchouc, Verre, Plastique, Eau
		 {  0.05f, 0.05f, 0.1f, 0.2f      ,0.025f, 0.25f    , 0.0f},
	};

};

