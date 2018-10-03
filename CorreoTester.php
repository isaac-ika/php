<?php
	echo 'Correo Test<br />';

	/*$puerto = 465;
	$host = 'smtp.gmail.com';
	$nombreUsuario = 'vrsa9208@gmail.com';
	$claveUsuario = '';

	echo 'Host : '.$host.':'.$puerto.'<br />';
	echo 'Usuario : '.$nombreUsuario.'<br />';
	echo 'Password : '.$claveUsuario.'<br />';*/
	echo (extension_loaded('openssl')?'SSL loaded<br/>':'SSL not loaded<br/>')."\n";
 	require('config.inc.php');
      if(!class_exists("PHPMailer"))
	  		{
                echo "Agregando libreria PHPMailer<br/>";
                require('class.phpmailer.php');
	  		}
	$body="<div style='text-align:center'><img style='text-align:center' src='cid:PHD' alt='phd help desk' border=0 /></div><br /><br />".$body;

    // Send mail
//
    echo 'Preconstructor';
    $mail = new PHPMailer();
    $mail->SetLanguage('en', 'phpmailer/language/');
    $mail->SMTPDebug = 3;
    $mail->IsSMTP();
    $mail->Port= 25;
    $mail->Host = $Mail_host;
    $mail->SMTPAuth = false;
    $mail->SMTPSecure = '';
    $mail->Username = $Mail_usuario;
    $mail->Password = $Mail_clave;

    $mail->From = 'vsantiagos@caepccm.df.gob.mx';
    $mail->FromName = 'Mesa de ayuda';

    $mail->IsHTML(true);

    $mail->Subject = 'Correo_MA_Ok 2 Prueba';
    $mail->Body    = $body;

    //$mail->AddEmbeddedImage("./images/phd_150_20.gif", "PHD", "phd_150_20.gif",
                                          //"base64", "image/gif");

	$mail->AddAddress('seguridad@caepccm.df.gob.mx');
	//$mail->AddAddress('vsantiagos@caepccm.df.gob.mx');

    echo '<br/>Before Send<br/>';

    if (@$mail->Send())
        {
        	echo 'email enviado OK';
        }
    else
        {
        	echo "<br/>Error: ".$mail->ErrorInfo;
        }
?>