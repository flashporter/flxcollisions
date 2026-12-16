/* PlayState3.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char PlayState3_ImgMap[] = "data/map2.png";
const char PlayState3_ImgTiles[] = "data/tiles.png";
const char PlayState3_ImgBG[] = "data/bg.png";
const char PlayState3_ImgGibs[] = "data/gibs.png";
static const GameVT PlayState3_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState3_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState3_create,
};
static const As3GcRef PlayState3_gcRefs[] = {
	{(uint16_t)offsetof(PlayState3, cameras), 0},
	{(uint16_t)offsetof(PlayState3, members), 0},
	{(uint16_t)offsetof(PlayState3, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState3, _fps), 0},
	{(uint16_t)offsetof(PlayState3, _platform), 0},
};
const As3Class PlayState3_class = {
	"PlayState3", &FlxState_class, (void *(*)(void))PlayState3_new,
	.gvt = &PlayState3_gvt,
	.gcRefs = PlayState3_gcRefs,
	.gcRefCount = 5,
};

PlayState3 *PlayState3_new(void)
{
	PlayState3 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState3_class;
	self->length = NAN;
	PlayState3_ctor(self);
	return self;
}

void PlayState3_ctor(PlayState3 *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState3_create(PlayState3 *self)
{
	FlxEmitter *dispenser = NULL;
	FlxText *tx = NULL;
	Number _t1;
	uint32_t _t2;
	FlxPoint *_t3;
	AS3_SELF(self);
	/* Limit collision boundaries to just this screen (since we don't scroll in this one) */
	FlxRect_make((FlxRect *)FlxG_worldBounds, 0, 0, (Number)(FlxG_width), (Number)(FlxG_height));
	/* Background */
	FlxG_set_bgColor(0xffacbcd7u);
	/* The thing you can move around */
	AS3_STORE_FIELD(FlxSprite *, self, self->_platform, FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new(((Number)(((int64_t)FlxG_width - 64)) / 2), 200, NULL)), 64, 16, 0xff233e58u, false, NULL));
	AS3_NN(FlxSprite *, self->_platform)->immovable = true;
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_platform);
	/* Pour nuts and bolts out of the air */
	dispenser = FlxEmitter_new(((Number)(((int64_t)FlxG_width - 64)) / 2), (-64), 0);
	AS3_NN(FlxEmitter *, dispenser)->gravity = 200;
	FlxEmitter_setSize((FlxEmitter *)dispenser, 64, 64);
	FlxEmitter_setXSpeed((FlxEmitter *)dispenser, (-20), 20);
	FlxEmitter_setYSpeed((FlxEmitter *)dispenser, 50, 100);
	FlxEmitter_setRotation((FlxEmitter *)dispenser, (-720), 720);
	/* dispenser.bounce = 0.1; */
	FlxEmitter_makeParticles((FlxEmitter *)dispenser, PlayState3_ImgGibs, 300, 16, true, 0.5);
	FlxEmitter_start((FlxEmitter *)dispenser, false, 5, 0.025, 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)dispenser);
	/* Instructions and stuff */
	tx = (_t1 = (Number)(((int64_t)FlxG_height - 12)), _t2 = FlxG_width, FlxText_new(2, _t1, _t2, NativeText_lang("PlayState3.create#1", "Interact with ARROWS + SPACE, or press ENTER for next demo."), true));
	_t3 = AS3_NN(FlxText *, tx)->scrollFactor, AS3_NN(FlxPoint *, _t3)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxText *, tx)->scrollFactor)->y = 0);
	V_FlxSprite_set_color(tx, AS3_UINT(0x49637a));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)tx);
}

void PlayState3_update(PlayState3 *self)
{
	Number v = NAN;
	AS3_SELF(self);
	/* Platform controls */
	v = 50;
	if (AS3_NN(Keyboard *, FlxG_keys)->SPACE) {
		v *= 3;
	}
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_platform)->velocity)->x = 0;
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT) {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_platform)->velocity)->x -= v;
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_platform)->velocity)->x += v;
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
	FlxG_collide(NULL, NULL, any_obj(NULL));
	if (Input_justReleased((Input *)FlxG_keys, "ENTER")) {
		FlxG_switchState((FlxState *)PlayState_new());
	}
}

void PlayState3_static_init(void)
{
}
