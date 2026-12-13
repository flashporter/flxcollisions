/* Player.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Player_ImgPlayer[] = "data/player.png";
static const GameVT Player_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Player_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Player_gcRefs[] = {
	{(uint16_t)offsetof(Player, cameras), 0},
	{(uint16_t)offsetof(Player, velocity), 0},
	{(uint16_t)offsetof(Player, acceleration), 0},
	{(uint16_t)offsetof(Player, drag), 0},
	{(uint16_t)offsetof(Player, maxVelocity), 0},
	{(uint16_t)offsetof(Player, scrollFactor), 0},
	{(uint16_t)offsetof(Player, _point), 0},
	{(uint16_t)offsetof(Player, _rect), 0},
	{(uint16_t)offsetof(Player, last), 0},
	{(uint16_t)offsetof(Player, path), 0},
	{(uint16_t)offsetof(Player, origin), 0},
	{(uint16_t)offsetof(Player, offset), 0},
	{(uint16_t)offsetof(Player, scale), 0},
	{(uint16_t)offsetof(Player, blend), 0},
	{(uint16_t)offsetof(Player, framePixels), 0},
	{(uint16_t)offsetof(Player, _animations), 0},
	{(uint16_t)offsetof(Player, _curAnim), 0},
	{(uint16_t)offsetof(Player, _callback), 1},
	{(uint16_t)offsetof(Player, _pixels), 0},
	{(uint16_t)offsetof(Player, _flashPoint), 0},
	{(uint16_t)offsetof(Player, _flashRect), 0},
	{(uint16_t)offsetof(Player, _flashRect2), 0},
	{(uint16_t)offsetof(Player, _flashPointZero), 0},
	{(uint16_t)offsetof(Player, _colorTransform), 0},
	{(uint16_t)offsetof(Player, _matrix), 0},
};
const As3Class Player_class = {
	"Player", &FlxSprite_class, NULL,
	.gvt = &Player_gvt,
	.gcRefs = Player_gcRefs,
	.gcRefCount = 25,
};

Player *Player_new(Number X, Number Y)
{
	if (!Player_inited)
		Player_static_init();
	Player *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Player_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->mass = NAN;
	self->elasticity = NAN;
	self->angle = NAN;
	self->angularVelocity = NAN;
	self->angularAcceleration = NAN;
	self->angularDrag = NAN;
	self->maxAngular = NAN;
	self->_flickerTimer = NAN;
	self->health = NAN;
	self->pathSpeed = NAN;
	self->pathAngle = NAN;
	self->_frameTimer = NAN;
	AS3_STORE_WB_ANY(self->_callback, ANY_NULL);
	self->_alpha = NAN;
	self->_bakedRotation = NAN;
	Player_ctor(self, X, Y);
	return self;
}

void Player_ctor(Player *self, Number X, Number Y)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Player_ImgPlayer, true, false, 0, 0, false);
	AS3_NN(FlxPoint *, self->maxVelocity)->x = 100;
	/* walking speed */
	AS3_NN(FlxPoint *, self->acceleration)->y = 400;
	/* gravity */
	AS3_NN(FlxPoint *, self->drag)->x = (AS3_NN(FlxPoint *, self->maxVelocity)->x * 4);
	/* deceleration (sliding to a stop) */
	/* tweak the bounding box for better feel */
	self->width = 8;
	self->height = 10;
	AS3_NN(FlxPoint *, self->offset)->x = 3;
	AS3_NN(FlxPoint *, self->offset)->y = 3;
	FlxSprite_addAnimation((FlxSprite *)self, "idle", LIST(any_num(0)), 0, false);
	FlxSprite_addAnimation((FlxSprite *)self, "walk", LIST(any_num(1), any_num(2), any_num(3), any_num(0)), 10, true);
	FlxSprite_addAnimation((FlxSprite *)self, "walk_back", LIST(any_num(3), any_num(2), any_num(1), any_num(0)), 10, true);
	FlxSprite_addAnimation((FlxSprite *)self, "flail", LIST(any_num(1), any_num(2), any_num(3), any_num(0)), 18, true);
	FlxSprite_addAnimation((FlxSprite *)self, "jump", LIST(any_num(4)), 0, false);
}

void Player_update(Player *self)
{
	AS3_SELF(self);
	/* Smooth slidey walking controls */
	AS3_NN(FlxPoint *, self->acceleration)->x = 0;
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT) {
		AS3_NN(FlxPoint *, self->acceleration)->x -= AS3_NN(FlxPoint *, self->drag)->x;
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		AS3_NN(FlxPoint *, self->acceleration)->x += AS3_NN(FlxPoint *, self->drag)->x;
	}
	if (FlxObject_isTouching((FlxObject *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_FLOOR)))) {
		/* Jump controls */
		if (Input_justPressed((Input *)FlxG_keys, "SPACE")) {
			AS3_NN(FlxPoint *, self->velocity)->y = ((-(AS3_NN(FlxPoint *, self->acceleration)->y)) * 0.51);
			FlxSprite_play((FlxSprite *)self, "jump", false);
		/* Animations */
		} else if (AS3_NN(FlxPoint *, self->velocity)->x > 0) {
			FlxSprite_play((FlxSprite *)self, "walk", false);
		} else if (AS3_NN(FlxPoint *, self->velocity)->x < 0) {
			FlxSprite_play((FlxSprite *)self, "walk_back", false);
		} else {
			FlxSprite_play((FlxSprite *)self, "idle", false);
		}
	} else if (AS3_NN(FlxPoint *, self->velocity)->y < 0) {
		FlxSprite_play((FlxSprite *)self, "jump", false);
	} else {
		FlxSprite_play((FlxSprite *)self, "flail", false);
	}
}

bool Player_inited;
void Player_static_init(void)
{
	if (Player_inited)
		return;
	Player_inited = true;
	FlxSprite_static_init();
}
