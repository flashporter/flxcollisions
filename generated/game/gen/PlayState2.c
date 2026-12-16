/* PlayState2.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char PlayState2_ImgMap[] = "data/map2.png";
const char PlayState2_ImgTiles[] = "data/tiles.png";
const char PlayState2_ImgBG[] = "data/bg.png";
const char PlayState2_ImgGibs[] = "data/gibs.png";
static const GameVT PlayState2_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState2_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState2_create,
};
static const As3GcRef PlayState2_gcRefs[] = {
	{(uint16_t)offsetof(PlayState2, cameras), 0},
	{(uint16_t)offsetof(PlayState2, members), 0},
	{(uint16_t)offsetof(PlayState2, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState2, _fps), 0},
	{(uint16_t)offsetof(PlayState2, _focus), 0},
	{(uint16_t)offsetof(PlayState2, blocks), 0},
	{(uint16_t)offsetof(PlayState2, dispenser), 0},
};
const As3Class PlayState2_class = {
	"PlayState2", &FlxState_class, (void *(*)(void))PlayState2_new,
	.gvt = &PlayState2_gvt,
	.gcRefs = PlayState2_gcRefs,
	.gcRefCount = 7,
};

PlayState2 *PlayState2_new(void)
{
	PlayState2 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState2_class;
	self->length = NAN;
	PlayState2_ctor(self);
	return self;
}

void PlayState2_ctor(PlayState2 *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState2_create(PlayState2 *self)
{
	FlxSprite *block = NULL;
	uint32_t i = 0;
	FlxText *tx = NULL;
	Number _t1;
	Number _t2;
	uint32_t _t3;
	FlxPoint *_t4;
	AS3_SELF(self);
	/* Background */
	FlxG_set_bgColor(0xffacbcd7u);
	/* A bunch of blocks */
	AS3_STORE_FIELD(FlxGroup *, self, self->blocks, FlxGroup_new(0));
	for (i = 0; (int64_t)i < (int64_t)300; i++) {
		block = FlxSprite_makeGraphic((FlxSprite *)(_t1 = (FlxU_floor((FlxG_random() * 40)) * 16), FlxSprite_new(_t1, (FlxU_floor((FlxG_random() * 30)) * 16), NULL)), 16, 16, 0xff233e58u, false, NULL);
		AS3_NN(FlxSprite *, block)->immovable = true;
		AS3_NN(FlxSprite *, block)->moves = false;
		AS3_NN(FlxSprite *, block)->active = false;
		FlxGroup_add((FlxGroup *)self->blocks, (FlxBasic *)block);
	}
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->blocks);
	/* Shoot nuts and bolts all over */
	AS3_STORE_FIELD(FlxEmitter *, self, self->dispenser, FlxEmitter_new(0, 0, 0));
	AS3_NN(FlxEmitter *, self->dispenser)->gravity = 0;
	FlxEmitter_setSize((FlxEmitter *)self->dispenser, 640, 480);
	FlxEmitter_setXSpeed((FlxEmitter *)self->dispenser, (-100), 100);
	FlxEmitter_setYSpeed((FlxEmitter *)self->dispenser, (-100), 100);
	AS3_NN(FlxEmitter *, self->dispenser)->bounce = 0.65;
	FlxEmitter_makeParticles((FlxEmitter *)self->dispenser, PlayState2_ImgGibs, 300, 16, true, 0.8);
	FlxEmitter_start((FlxEmitter *)self->dispenser, false, 10, 0.05, 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->dispenser);
	/* Camera tracker */
	AS3_STORE_FIELD(FlxSprite *, self, self->_focus, FlxSprite_loadGraphic((FlxSprite *)(FlxSprite_new(((Number)FlxG_width / 2), ((Number)FlxG_height / 2), NULL)), PlayState2_ImgGibs, true, false, 0, 0, false));
	FlxSprite_set_frame(self->_focus, 3);
	FlxObject_set_solid((FlxObject *)self->_focus, false);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_focus);
	FlxCamera_follow((FlxCamera *)FlxG_camera, (FlxObject *)self->_focus, FlxCamera_STYLE_LOCKON);
	FlxCamera_setBounds((FlxCamera *)FlxG_camera, 0, 0, 640, 480, true);
	/* Instructions and stuff */
	tx = (_t2 = (Number)(((int64_t)FlxG_height - 12)), _t3 = FlxG_width, FlxText_new(2, _t2, _t3, NativeText_lang("PlayState2.create#1", "Interact with ARROWS + SPACE, or press ENTER for next demo."), true));
	_t4 = AS3_NN(FlxText *, tx)->scrollFactor, AS3_NN(FlxPoint *, _t4)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxText *, tx)->scrollFactor)->y = 0);
	V_FlxSprite_set_color(tx, AS3_UINT(0x49637a));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)tx);
}

void PlayState2_update(PlayState2 *self)
{
	Number focusSpeed = NAN;
	AS3_SELF(self);
	/* camera controls */
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_focus)->velocity)->x = 0;
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_focus)->velocity)->y = 0;
	focusSpeed = 200;
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT) {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_focus)->velocity)->x -= focusSpeed;
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_focus)->velocity)->x += focusSpeed;
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->UP) {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_focus)->velocity)->y -= focusSpeed;
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->DOWN) {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_focus)->velocity)->y += focusSpeed;
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
	FlxG_collide(NULL, NULL, any_obj(NULL));
	if (Input_justReleased((Input *)FlxG_keys, "ENTER")) {
		FlxG_switchState((FlxState *)PlayState3_new());
	}
}

void PlayState2_static_init(void)
{
}
