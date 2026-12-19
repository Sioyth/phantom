#include "Material.h"

#include "Renderer.h"

namespace Phantom
{
	Material::Material()
		: _shader(&Renderer::DefaultShader())
	{
	}

	void Material::SetShader(Shader* shader)
	{
		_shader = shader ? shader : &Renderer::DefaultShader();
	}

	void Material::Apply()
	{
		_shader->SetFloat3("_material._color", _color);
		_shader->SetFloat("_material._ambientReflectance", _ambientReflectance);
		_shader->SetFloat("_material._diffuseReflectance", _diffuseReflectance);
		_shader->SetFloat("_material._specularReflectance", _specularReflectance);
		_shader->SetFloat("_material._specularExponent", _specularExponent);
	}
}
