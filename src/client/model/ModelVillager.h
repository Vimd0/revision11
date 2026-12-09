#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// big nose box (field_40340_a), robed body (field_40338_b), the fused
// crossed-arms block (field_40339_c) and two legs (field_40336_d /
// field_40337_e). Uses its own 64x64 texture size rather than the ModelBase default.
class ModelVillager : public ModelBase
{
public:
    ModelVillager();
    explicit ModelVillager(float f);
    ModelVillager(float f, float f1);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* field_40340_a;
    ModelRenderer* field_40338_b;
    ModelRenderer* field_40339_c;
    ModelRenderer* field_40336_d;
    ModelRenderer* field_40337_e;
    ModelRenderer* villagerHood;
    bool renderHood;
    int field_40334_f;
    int field_40335_g;
    bool field_40341_n;
    bool field_40342_o;
};

} // namespace RevisionEngine

