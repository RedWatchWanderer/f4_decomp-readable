// Functions of bsmain/BSProceduralLightningController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x141cf5950
namespace ns_BSProceduralLightningController_Update {
struct Controller;
struct Node;
struct Child;
struct Track;
struct Target;

struct NodeVtable { void* base[58]; void (*Attach)(Node*,Child*,bool); };
struct Node { NodeVtable* methods; };
struct TargetVtable { void* base[4]; Node* (*GetNode)(Target*); };
struct Target { TargetVtable* methods; };
struct ControllerVtable { void* base[46]; float (*ScaledTime)(Controller*,float); };
struct TrackVtable { void* base[45]; bool (*Sample)(Track*,float,void*,bool*); };
struct Track { TrackVtable* methods; };
struct ChildVtable {
    void* base[42]; void (*SetProperty)(Child*,void*); void* update[2]; void (*SetHidden)(Child*,bool);
};
struct Color { float r,g,b; };
struct Appearance { Color color; float alpha;
 void Assign(const Appearance& other) { float opacity=other.alpha; color=other.color; float* pAlpha=&alpha; *pAlpha=opacity; }
 void CopyFrom(const Appearance& other) { float opacity=other.alpha; color=other.color; alpha=opacity; } };
struct Child { ChildVtable* methods; void* properties[35]; Appearance tint; };
struct Sequence { void* data; void* channel; void* settings[4]; Appearance tint; };
struct Pending { virtual ~Pending(); void Release() { if(!_InterlockedDecrement(&references)) delete this; } void* header[3]; Sequence sequence; void* state[11]; unsigned kind; volatile long references; bool ready; };
struct Template { void* properties[38]; void* property; void* material; };
struct Flags { unsigned short bits; bool active() const { return (bits >> 3) & 1; } bool reset() const { return (bits >> 5) & 1; } bool scaled() const { return (bits >> 6) & 1; } bool dirty() const { return (bits >> 7) & 1; } };
struct Controller {
    ControllerVtable* methods; void* owner; Flags flags; float frequency,phase,start,stop,previous; float lastTime, delta,time;
    Target* target; void* next; void* children[11]; Child* child; void* parent;
    Sequence sequence; void* tracks[7]; Track* visibleTrack; Track* alternateTrack;
    void* animation[8]; void* state[2]; float weight,ratio; unsigned short mode;
    bool animated,changed; Pending* pending; bool visible,alternate;
};
extern const float NiInterpController_INVALID_TIME;
extern __declspec(thread) int etMemContextS_2;
extern void BSProceduralLightningController_UpdateGenerationParams(Controller*,float);
extern void BSProceduralLightningController_UpdateProcessParams(Controller*,float);
extern void BSProceduralLightningController_AddTasklet(Controller*);
extern void BSProceduralLightningTasklet_GetShape(Pending*,Child**);
extern void BSProceduralGeometry_Lightning_Instance_operator_assign(Sequence*,Sequence*);
extern Template* BSProceduralLightningController_GetPropertyHolder(Controller*);
extern void BSShaderProperty_ClearRenderPasses(void*);
extern void BSGeometry_AttachProperty_NiShadeProperty(Child*,void*);
extern void (*QueueAddGeom_NiAVObject_NiNode)(Child*,Node*);
extern void BSTEventSource_BSProceduralGeomEvent_Notify(void*,Child**);
extern void BSProceduralGeometry_Lightning_Process(void*,Sequence*);
extern void BSDynamicTriShape_UpdateDynamicPositions(Child*,void*,unsigned);

struct AllocationContext { int previous; void Enter(int context) { previous=etMemContextS_2; etMemContextS_2=context; } void Leave() { etMemContextS_2=previous; } };
void BSProceduralLightningController_Update(Controller* controller,const float* clock) {
    AllocationContext context;
    context.Enter(92);
    {
    if(controller->flags.reset()) controller->time=NiInterpController_INVALID_TIME;
    Target* target=controller->target;
    Node* node=0;
    if(target) node=target->methods->GetNode(target);
    float time=*clock;
    if(!controller->flags.active() || (time==controller->lastTime && !controller->flags.dirty())) goto done;
    if(controller->flags.scaled()) {
        float scaled=controller->methods->ScaledTime(controller,time);
        if(scaled==controller->time && !controller->flags.dirty()) goto done;
        controller->time=scaled;
    }
    controller->flags.bits &= 0xff7f;
    if(!node) goto done;
    bool visible=false,alternate=false,sample=false;
    Track* track=controller->visibleTrack;
    if(track && track->methods->Sample(track,controller->time,0,&sample)) visible=sample;
    track=controller->alternateTrack;
    if(track && track->methods->Sample(track,controller->time,0,&sample)) alternate=sample;
    Child*& child=controller->child;
    if(!child && !controller->pending) {
        BSProceduralLightningController_UpdateGenerationParams(controller,controller->time);
        BSProceduralLightningController_UpdateProcessParams(controller,controller->time);
        BSProceduralLightningController_AddTasklet(controller);
    }
    if(controller->pending && controller->pending->ready) {
        BSProceduralLightningTasklet_GetShape(controller->pending,&child);
        BSProceduralGeometry_Lightning_Instance_operator_assign(&controller->sequence,&controller->pending->sequence);
        if(controller->pending) {
            controller->pending->Release();
            controller->pending=0;
        }
        if(controller->child) {
            Template* model=BSProceduralLightningController_GetPropertyHolder(controller);
            if(model) {
                if(model->material) BSShaderProperty_ClearRenderPasses(model->material);
                BSGeometry_AttachProperty_NiShadeProperty(child,model->material);
                child->methods->SetProperty(child,model->property);
            }
            if(QueueAddGeom_NiAVObject_NiNode) QueueAddGeom_NiAVObject_NiNode(child,node);
            else node->methods->Attach(node,child,true);
            Child* current=child;
            BSTEventSource_BSProceduralGeomEvent_Notify(controller->children,&current);
        }
    }
    if(child) {
        child->methods->SetHidden(child,!visible);
        if(visible) {
            if(controller->visible!=visible || controller->alternate!=alternate) {
                BSProceduralLightningController_UpdateProcessParams(controller,controller->time);
                controller->changed=true;
                BSProceduralGeometry_Lightning_Process(controller->state,&controller->sequence);
                BSDynamicTriShape_UpdateDynamicPositions(child,controller->sequence.channel,0);
                child->tint.CopyFrom(controller->sequence.tint);
                Child* current=child;
                BSTEventSource_BSProceduralGeomEvent_Notify(controller->children,&current);
            } else if(controller->animated) {
                float last=controller->weight;
                BSProceduralLightningController_UpdateProcessParams(controller,controller->time);
                if(last!=0) {
                    Child* activeChild=child;
                    controller->ratio=controller->weight/last;
                    controller->changed=false;
                    controller->sequence.tint.Assign(activeChild->tint);
                    BSProceduralGeometry_Lightning_Process(controller->state,&controller->sequence);
                    child->tint.CopyFrom(controller->sequence.tint);
                    BSDynamicTriShape_UpdateDynamicPositions(child,controller->sequence.channel,0);
                }
            }
        }
    }
    controller->visible=visible;
    controller->alternate=alternate;
    }
done:
    context.Leave();
}
}   // namespace ns_BSProceduralLightningController_Update
