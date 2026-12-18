/* FlxCollisions.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxCollisions_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef FlxCollisions_gcRefs[] = {
	{(uint16_t)offsetof(FlxCollisions, _listeners), 1},
	{(uint16_t)offsetof(FlxCollisions, _dispatchTarget), 1},
	{(uint16_t)offsetof(FlxCollisions, name), 0},
	{(uint16_t)offsetof(FlxCollisions, _mask), 0},
	{(uint16_t)offsetof(FlxCollisions, _maskOwner), 0},
	{(uint16_t)offsetof(FlxCollisions, _parent), 0},
	{(uint16_t)offsetof(FlxCollisions, loadedBy), 0},
	{(uint16_t)offsetof(FlxCollisions, blendMode), 0},
	{(uint16_t)offsetof(FlxCollisions, filters), 0},
	{(uint16_t)offsetof(FlxCollisions, scrollRect), 0},
	{(uint16_t)offsetof(FlxCollisions, opaqueBackground), 1},
	{(uint16_t)offsetof(FlxCollisions, accessibilityProperties), 1},
	{(uint16_t)offsetof(FlxCollisions, scale9Grid), 0},
	{(uint16_t)offsetof(FlxCollisions, _clipBd), 0},
	{(uint16_t)offsetof(FlxCollisions, _filterBd), 0},
	{(uint16_t)offsetof(FlxCollisions, _cacheBd), 0},
	{(uint16_t)offsetof(FlxCollisions, _ct), 0},
	{(uint16_t)offsetof(FlxCollisions, focusRect), 1},
	{(uint16_t)offsetof(FlxCollisions, contextMenu), 1},
	{(uint16_t)offsetof(FlxCollisions, _children), 0},
	{(uint16_t)offsetof(FlxCollisions, hitArea), 0},
	{(uint16_t)offsetof(FlxCollisions, soundTransform), 1},
	{(uint16_t)offsetof(FlxCollisions, _graphics), 0},
	{(uint16_t)offsetof(FlxCollisions, _state), 0},
	{(uint16_t)offsetof(FlxCollisions, _mouse), 0},
	{(uint16_t)offsetof(FlxCollisions, _iState), 0},
	{(uint16_t)offsetof(FlxCollisions, _requestedState), 0},
	{(uint16_t)offsetof(FlxCollisions, _focus), 0},
	{(uint16_t)offsetof(FlxCollisions, _soundTray), 0},
	{(uint16_t)offsetof(FlxCollisions, _soundTrayBars), 0},
	{(uint16_t)offsetof(FlxCollisions, _debugger), 0},
	{(uint16_t)offsetof(FlxCollisions, _replay), 0},
	{(uint16_t)offsetof(FlxCollisions, _replayCancelKeys), 0},
	{(uint16_t)offsetof(FlxCollisions, _replayCallback), 1},
};
const As3Class FlxCollisions_class = {
	"FlxCollisions", &FlxGame_class, (void *(*)(void))FlxCollisions_new,
	.gvt = &FlxCollisions_gvt,
	.gcRefs = FlxCollisions_gcRefs,
	.gcRefCount = 34,
};

FlxCollisions *FlxCollisions_new(void)
{
	if (!FlxCollisions_inited)
		FlxCollisions_static_init();
	FlxCollisions *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxCollisions_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	FlxCollisions_ctor(self);
	return self;
}

void FlxCollisions_ctor(FlxCollisions *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 320, 240, &PlayState_class, 2, 40, 40, false));
	self->forceDebugger = true;
}

bool FlxCollisions_inited;
void FlxCollisions_static_init(void)
{
	if (FlxCollisions_inited)
		return;
	FlxCollisions_inited = true;
	FlxGame_static_init();
}
