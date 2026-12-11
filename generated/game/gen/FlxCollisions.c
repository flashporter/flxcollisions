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
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
const As3Class FlxCollisions_class = {
	"FlxCollisions", &FlxGame_class, (void *(*)(void))FlxCollisions_new,
	.gvt = &FlxCollisions_gvt,
};

FlxCollisions *FlxCollisions_new(void)
{
	if (!FlxCollisions_inited)
		FlxCollisions_static_init();
	FlxCollisions *self = as3_alloc_obj(sizeof *self);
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
