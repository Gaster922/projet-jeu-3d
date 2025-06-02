#include "GOCaseDepart.h"

LE::GOCaseDepart::GOCaseDepart(Vector3 position)
	: GO3DModel("3D/Begin.glb") // Spécifier un modèle 3D pour la case de départ
{
	SetPosition3D(position);
	SetColor(GREEN);
	SetName("CaseDepart");
}
