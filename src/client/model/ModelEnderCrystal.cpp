#include "client/model/ModelEnderCrystal.h"

#include "platform/GL.h"
#include "client/model/ModelRenderer.h"

namespace RevisionEngine
{

ModelEnderCrystal::ModelEnderCrystal(float)
{
    field_41058_h = new ModelRenderer(this, "glass");
    field_41058_h->setTextureOffset(0, 0)->addBox(-4.0f, -4.0f, -4.0f, 8, 8, 8, 0.0f);
    field_41057_g = new ModelRenderer(this, "cube");
    field_41057_g->setTextureOffset(32, 0)->addBox(-4.0f, -4.0f, -4.0f, 8, 8, 8, 0.0f);
    field_41059_i = new ModelRenderer(this, "base");
    field_41059_i->setTextureOffset(0, 16)->addBox(-6.0f, 0.0f, -6.0f, 12, 4, 12, 0.0f);
}

void ModelEnderCrystal::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    (void)f;
    (void)f3;
    (void)f4;
    glPushMatrix();
    glScalef(2.0f, 2.0f, 2.0f);
    glTranslatef(0.0f, -0.5f, 0.0f);
    field_41059_i->render(f5);
    glRotatef(f1, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, 0.8f + f2, 0.0f);
    glRotatef(60.0f, 0.7071f, 0.0f, 0.7071f);
    field_41058_h->render(f5);
    float f6 = 0.875f;
    glScalef(f6, f6, f6);
    glRotatef(60.0f, 0.7071f, 0.0f, 0.7071f);
    glRotatef(f1, 0.0f, 1.0f, 0.0f);
    field_41058_h->render(f5);
    glScalef(f6, f6, f6);
    glRotatef(60.0f, 0.7071f, 0.0f, 0.7071f);
    glRotatef(f1, 0.0f, 1.0f, 0.0f);
    field_41057_g->render(f5);
    glPopMatrix();
}

void ModelEnderCrystal::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelBase::setRotationAngles(f, f1, f2, f3, f4, f5);
}

} // namespace RevisionEngine
