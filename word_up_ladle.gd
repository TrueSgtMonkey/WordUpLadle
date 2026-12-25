extends CenterContainer

@onready var vertical_rows: VBoxContainer = $VerticalRows
@onready var hrows: Array = [
	[$VerticalRows/Row0/CB1, $VerticalRows/Row0/CB2, $VerticalRows/Row0/CB3, $VerticalRows/Row0/CB4, $VerticalRows/Row0/CB5, $VerticalRows/Row0/CB6],
	[$VerticalRows/Row1/CB1, $VerticalRows/Row1/CB2, $VerticalRows/Row1/CB3, $VerticalRows/Row1/CB4, $VerticalRows/Row1/CB5, $VerticalRows/Row1/CB6],
	[$VerticalRows/Row2/CB1, $VerticalRows/Row2/CB2, $VerticalRows/Row2/CB3, $VerticalRows/Row2/CB4, $VerticalRows/Row2/CB5, $VerticalRows/Row2/CB6],
	[$VerticalRows/Row3/CB1, $VerticalRows/Row3/CB2, $VerticalRows/Row3/CB3, $VerticalRows/Row3/CB4, $VerticalRows/Row3/CB5, $VerticalRows/Row3/CB6],
	[$VerticalRows/Row4/CB1, $VerticalRows/Row4/CB2, $VerticalRows/Row4/CB3, $VerticalRows/Row4/CB4, $VerticalRows/Row4/CB5, $VerticalRows/Row4/CB6],
	[$VerticalRows/Row5/CB1, $VerticalRows/Row5/CB2, $VerticalRows/Row5/CB3, $VerticalRows/Row5/CB4, $VerticalRows/Row5/CB5, $VerticalRows/Row5/CB6],
]

var single_element_size: Vector2 = Vector2()
var current_row: int = 0
var current_col: int = 0

func _ready() -> void:
	single_element_size = hrows[0][0].size
	offset_transform_position.x = -((single_element_size.x * 3) - (single_element_size.x * 0.5))

func _input(event: InputEvent) -> void:
	if event is InputEventKey:
		process_func_keycode(event.as_text_keycode())

func process_func_keycode(key_code: String):
	print(key_code)
