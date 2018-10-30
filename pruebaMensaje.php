<?php
echo "entro";
	require('config.inc.php');
      if(!class_exists("PHPMailer"))
	  		{require('class.phpmailer.php');
	  		}
	$body="<div style='text-align:center'><img style='text-align:center' src='cid:PHD' alt='phd help desk' border=0 /></div><br /><br />".$body;

    // Send mail

    $mail = new PHPMailer();
    //$mail->SetLanguage( 'en', 'phpmailer/language/' );
    $mail->SMTPDebug = 0;
    $mail->IsSMTP();
    $mail->Port= $Mail_port;
    $mail->Host = $Mail_host;
    $mail->SMTPAuth = true;
    $mail->SMTPSecure = "tls";
    //$mail->Username = $Mail_usuario;
    $mail->Password = $Mail_clave;

    $mail->From = $from_e_mail;
    $mail->FromName = $from_ape_y_nom;

    $mail->IsHTML(true);

    $mail->Subject = $subject;
    $mail->Body    = $body;

    $mail->AddEmbeddedImage("./images/phd_150_20.gif", "PHD", "phd_150_20.gif",
                                          "base64", "image/gif");

	$mail->AddAddress($to_e_mail,$to_ape_y_nom);

    if (@$mail->Send())
        {return "";
        }
    else
        { ## Guardo el error de envío de correo
          // Save the e-mail send error
          
          $body=mysql_real_escape_string(html_entity_decode($body,ENT_QUOTES,"ISO-8859-1"));
          $error=mysql_real_escape_string(html_entity_decode($mail->ErrorInfo,ENT_QUOTES,"ISO-8859-1"));
          $query="INSERT INTO e_mail_error VALUES
                  (NOW(),
                   '$from_ape_y_nom',
                   '$from_e_mail',
                   '$to_ape_y_nom',
                   '$to_e_mail',
                   '$subject',
                   '$body',
                   '$error')";
                   
          $insert=mysql_query($query) or die (mysql_error());
          return $mail->ErrorInfo;
        }
?>