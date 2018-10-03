<?php
/*
	Función para regresar de manera asincrona las subareas
	de un area que se envia como parametro.
	Víctor Orlando Santiago Sánchez
	08-09-2016
*/
require('config.inc.php');

header('Content-type: application/json; charset=utf-8');

$Conect=mysql_connect($Host,$Usuario,$Contrasena) or die (mysql_error());
$Uso=mysql_select_db($Base) or die (mysql_error());

$atributo = utf8_decode($_POST['atributo']);
$query = "SELECT * FROM atributo WHERE atributo = '$atributo' AND activo = 'S' ORDER BY valor ASC;";

$result = mysql_query($query);

$arr = array();
$arr['atributos'] = array();

while ($row = mysql_fetch_array($result))
{
	$arr['atributos'][] = utf8_encode($row[valor]);
}

$arr['status'] = 'OK'; 
echo json_encode($arr);

?>