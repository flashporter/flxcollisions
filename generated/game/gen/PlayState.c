/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char PlayState_ImgMap[] = "data/map.png";
const char PlayState_ImgTiles[] = "data/tiles.png";
const char PlayState_ImgBG[] = "data/bg.png";
const char PlayState_ImgGibs[] = "data/gibs.png";
const char PlayState_ImgPusher[] = "data/pusher.png";
const char PlayState_ImgElevator[] = "data/elevator.png";
const char PlayState_ImgCrate[] = "data/crate.png";
static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)PlayState_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, _level), 0},
	{(uint16_t)offsetof(PlayState, _player), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 5,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	FlxSprite *decoration = NULL;
	FlxPath *path = NULL;
	FlxSprite *sprite = NULL;
	FlxPoint *destination = NULL;
	As3List *crates = NULL;
	uint32_t i = 0;
	FlxEmitter *dispenser = NULL;
	FlxText *tx = NULL;
	Any _t1;
	Any _t2;
	Any _t3;
	Any _t4;
	Any _t5;
	Any _t6;
	const char *_t7;
	uint32_t _t8;
	FlxPoint *_t9;
	Number _t10;
	uint32_t _t11;
	FlxPoint *_t12;
	AS3_SELF(self);
	/* Background */
	FlxG_set_bgColor(0xffacbcd7u);
	decoration = FlxSprite_new(256, 159, PlayState_ImgBG);
	AS3_NN(FlxSprite *, decoration)->moves = false;
	FlxObject_set_solid((FlxObject *)decoration, false);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)decoration);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)FlxText_setFormat((FlxText *)(FlxText_new(32, 36, 96, "collision", true)), NULL, 16, AS3_UINT(0x778ea1), "center", 0));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)FlxText_setFormat((FlxText *)(FlxText_new(32, 60, 96, "DEMO", true)), NULL, 24, AS3_UINT(0x778ea1), "center", 0));
	/* Create the elevator and put it on a up and down path */
	sprite = FlxSprite_new(208, 80, PlayState_ImgElevator);
	AS3_NN(FlxSprite *, sprite)->immovable = true;
	destination = FlxObject_getMidpoint((FlxObject *)sprite, NULL);
	AS3_NN(FlxPoint *, destination)->y += 112;
	path = FlxPath_new((_t1 = any_obj(FlxObject_getMidpoint((FlxObject *)sprite, NULL)), LIST(_t1, any_obj(destination))));
	FlxObject_followPath((FlxObject *)sprite, path, 40, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_PATH_YOYO)), false);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)sprite);
	/* Create the side-to-side pusher object and put it on a different path */
	sprite = FlxSprite_new(96, 208, PlayState_ImgPusher);
	AS3_NN(FlxSprite *, sprite)->immovable = true;
	destination = FlxObject_getMidpoint((FlxObject *)sprite, NULL);
	AS3_NN(FlxPoint *, destination)->x += 56;
	path = FlxPath_new((_t2 = any_obj(FlxObject_getMidpoint((FlxObject *)sprite, NULL)), LIST(_t2, any_obj(destination))));
	FlxObject_followPath((FlxObject *)sprite, path, 40, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_PATH_YOYO)), false);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)sprite);
	/* Then add the player, its own class with its own logic */
	AS3_STORE_FIELD(Player *, self, self->_player, Player_new(32, 176));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_player);
	/* Then create the crates that are sprinkled around the level */
	crates = (_t3 = any_obj(FlxPoint_new(64, 208)), _t4 = any_obj(FlxPoint_new(108, 176)), _t5 = any_obj(FlxPoint_new(140, 176)), _t6 = any_obj(FlxPoint_new(192, 208)), LIST(_t3, _t4, _t5, _t6, any_obj(FlxPoint_new(272, 48))));
	for (i = 0; i < AS3_NN(As3List *, crates)->length; i++) {
		sprite = FlxSprite_new(AS3_NN(FlxPoint *, (AS3_AS(any_to_inst(List_get(crates, (int32_t)(i))), FlxPoint)))->x, AS3_NN(FlxPoint *, (AS3_AS(any_to_inst(List_get(crates, (int32_t)(i))), FlxPoint)))->y, PlayState_ImgCrate);
		AS3_NN(FlxSprite *, sprite)->height = (AS3_NN(FlxSprite *, sprite)->height - 1);
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, sprite)->acceleration)->y = 400;
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, sprite)->drag)->x = 200;
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)sprite);
	}
	/* This is the thing that spews nuts and bolts */
	dispenser = FlxEmitter_new(32, 40, 0);
	FlxEmitter_setSize((FlxEmitter *)dispenser, 8, 40);
	FlxEmitter_setXSpeed((FlxEmitter *)dispenser, 100, 240);
	FlxEmitter_setYSpeed((FlxEmitter *)dispenser, (-50), 50);
	AS3_NN(FlxEmitter *, dispenser)->gravity = 300;
	AS3_NN(FlxEmitter *, dispenser)->bounce = 0.3;
	FlxEmitter_makeParticles((FlxEmitter *)dispenser, PlayState_ImgGibs, 100, 16, true, 0.8);
	FlxEmitter_start((FlxEmitter *)dispenser, false, 10, 0.035, 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)dispenser);
	/* Basic level structure */
	AS3_STORE_FIELD(FlxTilemap *, self, self->_level, FlxTilemap_new());
	_t7 = ((FlxTilemap_inited ? (void)0 : FlxTilemap_static_init()), FlxTilemap_imageToCSV(PlayState_ImgMap, false, 2)), FlxTilemap_loadMap((FlxTilemap *)self->_level, _t7, PlayState_ImgTiles, 0, 0, FlxTilemap_ALT, 0, 1, 1);
	FlxTilemap_follow((FlxTilemap *)self->_level, NULL, 0, true);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_level);
	/* Library label in upper left */
	tx = (_t8 = AS3_UINT(((Number)FlxG_width / 4)), FlxText_new(2, 0, _t8, FlxG_getLibraryName(), true));
	_t9 = AS3_NN(FlxText *, tx)->scrollFactor, AS3_NN(FlxPoint *, _t9)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxText *, tx)->scrollFactor)->y = 0);
	V_FlxSprite_set_color(tx, AS3_UINT(0x778ea1));
	FlxText_set_shadow(tx, AS3_UINT(0x233e58));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)tx);
	/* Instructions */
	tx = (_t10 = (Number)(((int64_t)FlxG_height - 12)), _t11 = FlxG_width, FlxText_new(2, _t10, _t11, NativeText_lang("PlayState.create#5", "Interact with ARROWS + SPACE, or press ENTER for next demo."), true));
	_t12 = AS3_NN(FlxText *, tx)->scrollFactor, AS3_NN(FlxPoint *, _t12)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxText *, tx)->scrollFactor)->y = 0);
	V_FlxSprite_set_color(tx, AS3_UINT(0x778ea1));
	FlxText_set_shadow(tx, AS3_UINT(0x233e58));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)tx);
	/*part of silly path-finding test
	 FlxG.mouse.show();
	 FlxG.visualDebug = true;//*/
}

void PlayState_destroy(PlayState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_destroy((FlxGroup *)self));
	AS3_STORE_FIELD(FlxTilemap *, self, self->_level, NULL);
	AS3_STORE_FIELD(Player *, self, self->_player, NULL);
}

void PlayState_update(PlayState *self)
{
	AS3_SELF(self);
	/*silly path-finding test
	 if(FlxG.mouse.justPressed())
	 {
	 var path:FlxPath = _level.findPath(_player.getMidpoint(),FlxG.mouse,true,true);
	 if(path != null)
	 {
	 if(_player.path != null)
	 _player.path.destroy();
	 _player.followPath(path,80,FlxObject.PATH_FORWARD|FlxObject.PATH_HORIZONTAL_ONLY);
	 }
	 }//*/
	SUPER(FlxGroup_update((FlxGroup *)self));
	FlxG_collide(NULL, NULL, any_obj(NULL));
	if (Input_justReleased((Input *)FlxG_keys, "ENTER")) {
		FlxG_switchState((FlxState *)PlayState2_new());
	}
}

void PlayState_static_init(void)
{
}
