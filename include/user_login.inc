<?PHP
/*
    Nombre: user_login.inc
    Autor: Julio Tuozzo jtuozzo@p-hd.com.ar
    Función: Formulario de ingreso de usuario y contraseña
    Function: Form of user entrance and password
    Ver: 2.00
*/

include('head.inc');
echo "<body>
<h5>Acceso a usuarios</h5>

<br style='line-height:3.16;'/>
<div style='text-align:center'>

<a href='http://www.caepccm.df.gob.mx'><img SRC='./images/photo5.jpg.png' border='0' alt='PHD Help Desk'></a>

<br> <br> <br>

<h1>
<big><B></b></big></h1>

<br>
<h3> Si desea reportar un incidente o dar seguimiento a una solicitud ya realizada, por favor, ingrese al sistema o llame a la ext. 16443 o 16445. </h3></br>

</div>
<br style='line-height:3.8;'/>

<br />
<div id='login'>

   <h3 style='text-align:center'>$Log_in</h3><br />

   <form method='post' action='user_login.php' >
	$User: &nbsp; &nbsp; <input type='text' name='usuario' value='$usuario'  size='15' maxlength='15' /> <br /> <br />
    $Password: <input type='password' name='contrasenia' size='16'maxlength='16' /> <br /> <br />
    <input class='boton' type='submit' value='$Enter' name='submit'>

</div>

<p style='text-align:center' id='forgot_text'><a href='#' onfocus=\"document.getElementById('forgot').style.visibility='visible'; document.getElementById('forgot_text').style.visibility='hidden';
document.getElementById('error').style.visibility='hidden'; \">$Forgot_password</a></p>
<p class='error' id='error'> $mensaje </p>
<p style='visibility:hidden; text-align:center; font-weight:bold;' id='forgot'>
<img id='captcha' src='./securimage/securimage_show.php' alt='CAPTCHA Image' /><br /><br />
$Input_the_code <input type='text' name='captcha' size='4' maxlength='4' />
 $And_press  <input type='submit' class='boton' name='genera'  value='$Gener_new_pswd' onclick='this.value=\"Wait...\"' />  </p>

</form>
$js_muestro_captcha
</body>

</html>";
?>
